#include "Dashboard.h"
#include <algorithm>
#include <chrono>
#include <csignal>
#include <iostream>
#include <poll.h>
#include <stdexcept>
#include <sys/ioctl.h>
#include <unistd.h>

namespace {
    volatile sig_atomic_t stopping = 0, repaint = 0;
    void requestRepaint(int) { repaint = 1; }
    void stop(int) { stopping = 1; }

    void check(ot_status status) {
        if (status != OT_OK)
            throw runtime_error("OpenTUI error " + to_string(status));
    }

    void rgb(uint16_t channels[4], int color) {
        channels[0] = (color >> 16) & 255;
        channels[1] = (color >> 8) & 255;
        channels[2] = color & 255;
        channels[3] = 255;
    }

    int readByte(int timeout) {
        pollfd input{STDIN_FILENO, POLLIN, 0};
        if (poll(&input, 1, timeout) <= 0) return -1;
        unsigned char byte;
        return read(STDIN_FILENO, &byte, 1) == 1 ? byte : 3;
    }
}

long long Dashboard::now() {
    using namespace chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

void Dashboard::start() {
    const int version = OT_CONTEXT_ABI_VERSION;
    ot_context_options owner{sizeof(owner), version, 0, 32, 1048576, {}};
    ot_session_options output{sizeof(output), version, 4096, 256, 1048576, 0, 0};
    check(ot_context_create(&owner, &context));
    check(ot_session_create(context, &output, &session));
    if (!resize()) throw runtime_error("Cannot read terminal size.");

    // Read individual keys instead of waiting for a whole line.
    if (tcgetattr(STDIN_FILENO, &saved)) throw runtime_error("Cannot read terminal settings.");
    termios mode = saved;
    mode.c_lflag &= ~(ICANON | ECHO | ISIG | IEXTEN);
    mode.c_iflag &= ~(IXON | ICRNL);
    mode.c_cc[VMIN] = 1;
    mode.c_cc[VTIME] = 0;
    signal(SIGWINCH, requestRepaint);
    signal(SIGTERM, stop);
    signal(SIGHUP, stop);
    signal(SIGINT, stop);
    if (tcsetattr(STDIN_FILENO, TCSANOW, &mode)) throw runtime_error("Cannot enable key input.");
    terminalActive = true;
    cout << "\033[?1049h\033[?25l\033[?7l\033[2J\033[H" << flush;
}

Dashboard::~Dashboard() {
    if (terminalActive) {
        tcsetattr(STDIN_FILENO, TCSANOW, &saved);
        cout << "\033[0m\033[?7h\033[?25h\033[?1049l" << flush;
    }
    if (context) {
        ot_buffer_destroy(context, &buffer);
        ot_session_close(context, &session);
        ot_context_destroy(context);
    }
}

bool Dashboard::resize() {
    winsize size{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) || !size.ws_col || !size.ws_row)
        return false;
    if (columns == size.ws_col && rows == size.ws_row) return false;
    bool first = columns == 0;
    columns = size.ws_col;
    rows = size.ws_row;
    if (first) {
        ot_session_renderer_options view{sizeof(view), OT_CONTEXT_ABI_VERSION,
            size.ws_col, size.ws_row, 1, 0};
        ot_buffer_options layer{sizeof(layer), OT_CONTEXT_ABI_VERSION,
            size.ws_col, size.ws_row, OT_WIDTH_METHOD_UNICODE, 0};
        check(ot_session_attach_renderer(context, &session, &view));
        check(ot_buffer_create(context, &layer, &buffer));
    } else {
        check(ot_session_resize_renderer(context, &session, columns, rows));
        check(ot_buffer_resize(context, &buffer, columns, rows));
    }
    w = min(112, columns);
    h = min(34, rows);
    left = (columns - w) / 2;
    top = (rows - h) / 2;
    sky = h >= 29 ? 7 : h >= 23 ? 5 : 3;
    body = sky + 2;
    split = w * 47 / 100;
    return true;
}

void Dashboard::fill(int x, int y, int width, int height, int color) {
    if (width <= 0 || height <= 0) return;
    ot_buffer_draw_fill box{{sizeof(box), OT_CONTEXT_ABI_VERSION, OT_BUFFER_DRAW_FILL, 0},
        left + x, top + y, unsigned(width), unsigned(height), {}};
    rgb(box.background, color);
    check(ot_buffer_draw(context, &buffer, nullptr, &box.header, nullptr, nullptr, 0, nullptr, 0));
}

void Dashboard::text(int x, int y, const string& value, int color, int limit, bool bold) {
    if (value.empty() || x >= w || y < 0 || y >= h) return;
    ot_buffer_draw_text_record line{};
    line.header = {sizeof(line), OT_CONTEXT_ABI_VERSION, OT_BUFFER_DRAW_TEXT, OT_BUFFER_DRAW_FIT_ELLIPSIS};
    line.x = left + x;
    line.y = top + y;
    line.max_width = limit > 0 ? min(limit, w - x) : w - x;
    line.attributes = bold ? OT_ATTR_BOLD : 0;
    rgb(line.foreground, color);
    const auto* bytes = reinterpret_cast<const uint8_t*>(value.data());
    check(ot_buffer_draw(context, &buffer, nullptr, &line.header, nullptr, bytes, value.size(), nullptr, 0));
}

void Dashboard::present(bool force) {
    uint32_t result, written;
    check(ot_session_draw_buffer(context, &session, &buffer, 0, 0));
    check(ot_session_render(context, &session, force, &result));
    do {
        check(ot_session_drain_stdout(context, &session, 65536, &written));
    } while (written);
}

int Dashboard::readKey(int timeout) {
    int key = readByte(timeout);
    if (key != 27) return key;
    int prefix = readByte(35);
    if (prefix == -1) return 27;
    if (prefix != '[' && prefix != 'O') return -1;
    int end;
    do { end = readByte(35); } while (end >= 32 && end < 64);
    if (end == 'A') return Up;
    if (end == 'B') return Down;
    if (end == 'C') return Right;
    if (end == 'D') return Left;
    return -1;
}

void Dashboard::run(bool demo) {
    start();
    if (demo) loadSample();
    bool force = true;
    while (running && !stopping) {
        if (repaint) { repaint = 0; force = true; }
        bool resized = resize();
        draw();
        present(force || resized);
        force = false;
        int key = readKey(now() - changed < 320 ? 24 : 320);
        if (key == 3 || key == 4) break;
        if (key >= 0) force = true;
        if (key == 12) continue;
        if (key >= 0 && (w >= 64 && h >= 20)) handleKey(key);
        else if (key == 'q') break;
    }
}
