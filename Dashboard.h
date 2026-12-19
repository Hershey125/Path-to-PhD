#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "ProfileAnalyzer.h"
#include <opentui.h>
#include <termios.h>
#include <vector>

class Dashboard {
public:
    explicit Dashboard(const vector<IdealStudent>& options);
    ~Dashboard();
    Dashboard(const Dashboard&) = delete;
    Dashboard& operator=(const Dashboard&) = delete;
    void run(bool demo);

private:
    // The draft stays separate until the user confirms their focus.
    enum Key { Up = 256, Down, Left, Right };
    enum Page { Welcome, Basics, Entry, Focus, Profile, Progress, Picks };
    Page page = Welcome;
    const vector<IdealStudent>& options;
    Student student{"", "", "", 100};
    ProfileAnalyzer analyzer;
    vector<string> fields = vector<string>(7);
    vector<vector<string>> entries;
    vector<bool> checked;
    int choice = 0, focus = 0, field = 0, entry = 0;
    int experience = 0, skill = 0, pick = 0;
    bool sample = false, running = true;
    string notice;
    double startingSkillRatio = -1;
    long long changed = 0, noticeUntil = 0;
    void loadSample();
    void applyProfile();
    void refreshSkills();
    void navigate(Page destination);
    void handleKey(int key);
    void editField(int key);
    void notify(const string& message);

    void draw();
    void banner();
    void setupPage();
    void getProfile();
    void getProgress();
    void getRecommendations();
    void paragraph(int x, int y, int width, int rows, const string& value);
    void meter(int y, const string& name, double actual, double target, int color, double startRatio = -1);

    // OpenTUI owns the drawing buffer. Coordinates below are relative to our panel.
    ot_context* context = nullptr;
    ot_handle session{}, buffer{};
    termios saved{};
    bool terminalActive = false;
    int columns = 0, rows = 0, left = 0, top = 0;
    int w = 0, h = 0, sky = 0, body = 0, split = 0;
    void start();
    bool resize();
    void fill(int x, int y, int width, int height, int color);
    void text(int x, int y, const string& value, int color, int limit = 0, bool bold = false);
    void present(bool force);
    int readKey(int timeout);
    static long long now();
};
#endif
