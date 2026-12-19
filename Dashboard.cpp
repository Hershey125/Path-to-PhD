#include "Dashboard.h"
#include <algorithm>
#include <cmath>
#include <sstream>

namespace {
    const int night = 0x080e1e, panel = 0x101a30, raised = 0x1a2946, active = 0x203c51;
    const int white = 0xf3f5ff, quiet = 0x9cafd0, mint = 0x5defd1, purple = 0xb7a3ff;
    const int peach = 0xffbd82, coral = 0xff8199, blue = 0x76bcff;

    int cycle(int index, int count) {
        return count ? (index + count) % count : 0;
    }

    string number(double value) {
        ostringstream out;
        out << value;
        return out.str();
    }

    string repeat(const string& symbol, int count) {
        string line;
        for (int i = 0; i < count; i++) line += symbol;
        return line;
    }
}

Dashboard::Dashboard(const vector<IdealStudent>& choices)
    : options(choices), analyzer(choices.at(0)) {}

void Dashboard::navigate(Page destination) {
    page = destination;
    startingSkillRatio = -1;
    changed = now();
    notice.clear();
}

void Dashboard::notify(const string& message) {
    notice = message;
    noticeUntil = now() + 1900;
}

void Dashboard::loadSample() {
    sample = true;
    fields = {"Harsheet Subedi", "Electrical Engineering", "Undergraduate",
              "Berkeley City College", "PhD in Electrical Engineering", "3.9", "2"};
    entries = {
        {"RF Research Intern", "Fermilab", "Research", "Tested RF components and measured signals with an oscilloscope."},
        {"Research Intern", "Stanford", "Research", "Built a prototype to monitor plasma with a photodiode and an FPGA."}
    };
    choice = 0;
    applyProfile();
    for (int i = 0; i < options[focus].getSkillCount(); i++) {
        string name = options[focus].getSkill(i);
        checked[i] = name == "Verilog" || name == "FPGA prototyping";
    }
    refreshSkills();
}

void Dashboard::applyProfile() {
    student.setName(fields[0]);
    student.setMajor(fields[1]);
    student.setEducationLevel(fields[2]);
    student.setSchool(fields[3]);
    student.setAcademicGoal(fields[4]);
    student.setGPA(fields[5].empty() ? -1 : stod(fields[5]));
    student.clearExperiences();
    for (size_t i = 0; i < entries.size(); i++) {
        Experience item;
        item.setId(i + 1);
        item.setTitle(entries[i][0]);
        item.setOrganization(entries[i][1]);
        item.setType(entries[i][2]);
        item.setDescription(entries[i][3]);
        student.addExperience(item);
    }
    if (focus != choice || checked.empty())
        checked.assign(options[choice].getSkillCount(), false);
    focus = choice;
    analyzer = ProfileAnalyzer(options[focus]);
    experience = skill = pick = 0;
    refreshSkills();
    navigate(Progress);
}

// Rebuild the skills on each toggle so an unchecked item also leaves the profile.
void Dashboard::refreshSkills() {
    student.clearSkills();
    for (int i = 0; i < options[focus].getSkillCount(); i++) {
        if (!checked[i]) continue;
        Skill item;
        item.setName(options[focus].getSkill(i));
        student.addSkill(item);
    }
    analyzer.analyzeProfile(student, false);
    pick = 0;
}

void Dashboard::editField(int key) {
    vector<string>& form = page == Basics ? fields : entries[entry];
    string& value = form[field];
    bool type = page == Entry && field == 2;
    if (key == 27) {
        if (page == Entry) {
            field = 0;
            if (entry > 0) entry--;
            else navigate(Basics);
        } else {
            choice = 0;
            navigate(checked.empty() ? Welcome : Profile);
        }
        return;
    }
    notice.clear();
    if (key == Up || key == Down || key == 9) {
        field = cycle(field + (key == Up ? -1 : 1), form.size());
        return;
    }
    if (type && (key == Left || key == Right || key == ' ')) {
        const string types[] = {"Research", "Internship", "Other"};
        int index = value == types[0] ? 0 : value == types[1] ? 1 : 2;
        value = types[cycle(index + (key == Left ? -1 : 1), 3)];
        return;
    }
    if (key != 13 && key != 10) {
        if (type) return;
        if (key == 127 || key == 8) {
            if (value.empty()) return;
            size_t i = value.size() - 1;
            while (i > 0 && (value[i] & 0xc0) == 0x80) i--;
            value.erase(i);
        } else if (key == 21) value.clear();
        else if (key >= 32 && key < 256 && value.size() < 256) value += char(key);
        return;
    }
    if (++field < int(form.size())) return;
    field = 0;
    if (page == Basics) {
        if (fields[0].find_first_not_of(' ') == string::npos) {
            notify("Enter a name to start your profile.");
            return;
        }
        if (!fields[5].empty()) {
            istringstream input(fields[5]);
            double gpa;
            char extra;
            if (!(input >> gpa) || input >> extra || !(gpa >= 0 && gpa <= 4)) {
                field = 5;
                notify("GPA must be 0 to 4. Clear it with Ctrl+U to skip.");
                return;
            }
        }
        int count = 0;
        istringstream input(fields[6]);
        char extra;
        if (!fields[6].empty() && (!(input >> count) || input >> extra || count < 0 || count > 100)) {
            field = 6;
            notify("Enter a whole number between 0 and 100.");
            return;
        }
        entries.resize(count, {"", "", "Research", ""});
        entry = 0;
    } else {
        if (form[0].find_first_not_of(' ') == string::npos) {
            notify("Give this experience a title.");
            return;
        }
        entry++;
    }
    navigate(entry < int(entries.size()) ? Entry : Focus);
    choice = focus;
}

void Dashboard::handleKey(int key) {
    if (page == Basics || page == Entry) {
        editField(key);
        return;
    }
    bool enter = key == 13 || key == 10;
    if (key == 'q' || key == 'Q') { running = false; return; }
    int step = key == Up ? -1 : key == Down ? 1 : 0;
    if (page == Welcome || page == Focus) {
        int count = page == Welcome ? 2 : int(options.size());
        if (key == Left) step = -1;
        if (key == Right || key == 9) step = 1;
        choice = cycle(choice + step, count);
        if (key == 27 && page == Focus) {
            if (!checked.empty()) { choice = focus; navigate(Progress); }
            else if (entries.empty()) { field = 6; navigate(Basics); }
            else { field = 3; entry = entries.size() - 1; navigate(Entry); }
        } else if (enter) {
            if (page == Focus) applyProfile();
            else if (choice == 1) loadSample();
            else { sample = false; field = 0; navigate(Basics); }
        }
        return;
    }
    if (key == Left || key == Right || key == 9 || (key >= '1' && key <= '3')) {
        int index = key >= '1' && key <= '3' ? key - '1' : cycle(page - Profile + (key == Left ? -1 : 1), 3);
        navigate(Page(Profile + index));
    } else if (key == 'f') {
        choice = focus;
        navigate(Focus);
    } else if (key == 'e') {
        // Start each edit from the current profile, including after a canceled edit.
        fields = {student.getName(),student.getMajor(),student.getEducationLevel(),
                  student.getSchool(),student.getAcademicGoal(),
                  student.getGPA() < 0 ? "" : number(student.getGPA()),
                  to_string(student.getExperienceCount())};
        entries.clear();
        for (int i = 0; i < student.getExperienceCount(); i++) {
            Experience item = student.getExperience(i);
            entries.push_back({item.getTitle(), item.getOrganization(),
                               item.getType(), item.getDescription()});
        }
        field = 0;
        navigate(Basics);
    } else if (page == Profile) {
        experience = cycle(experience + step, student.getExperienceCount());
    } else if (page == Progress) {
        skill = cycle(skill + step, checked.size());
        if (enter || key == ' ') {
            startingSkillRatio = double(analyzer.getMatchedSkillCount()) / checked.size();
            checked[skill] = !checked[skill];
            refreshSkills();
            changed = now();
            if (analyzer.getRecommendationCount() == 0) notify("All checked targets met!  ✦");
            else if (analyzer.getMatchedSkillCount() == int(checked.size())) notify("✦  All focus skills matched!  ✦");
            else notify((checked[skill] ? "Added   " : "Removed   ") + options[focus].getSkill(skill));
        }
    } else if (page == Picks) {
        pick = cycle(pick + step, analyzer.getRecommendationCount());
        if (enter && analyzer.getRecommendationCount()) {
            string title = analyzer.getRecommendation(pick).getTitle();
            for (int i = 0; i < int(checked.size()); i++) {
                if (title == "Learn " + options[focus].getSkill(i)) {
                    skill = i;
                    navigate(Progress);
                    return;
                }
            }
            navigate(Profile);
        }
    }
}

// A pixel-art sunset. Each terminal row holds two rows of landscape.
void Dashboard::banner() {
    int height = page == Welcome ? h / 2 : sky;
    int base = height / 2 - (height >= 9 ? 1 : 0);
    int start = w * 38 / 100;
    int sun = w * 74 / 100;
    int radius = max(2, height / 2);
    const int shades[] = {0x11172f, 0x191e40, 0x232554, 0x312e6a, 0x46387e,
                          0x684a95, 0x925aa1, 0xbb6a98, 0xea8490, 0xffa178};
    for (int y = 0; y < height; y++) {
        fill(0, y, w, 1, shades[y * 10 / height]);
        fill(0, y, start, 1, panel);
    }
    for (int x = start; x < w; x++) {
        double u = double(x - start) / (w - start);
        int ridge = int(height * (1.38 - .22 * sin(21*u) - .13 * sin(44*u)));
        int peak = int(height * min(1.9, .28 + abs(u - .81)*4.8));
        int near = int(height * (1.72 - .18 * cos(13*u) - .10 * sin(21*u)));
        int slope = int(height * (.35 + u*3.3));
        for (int y = 0; y < height; y++) {
            int colors[2];
            for (int p = 0; p < 2; p++) {
                int v = y*2+p;
                int dx = x - sun, dy = v - height;
                int color = shades[y*10/height];
                if (dx*dx + dy*dy <= radius*radius && (dy < 1 || dy % 3))
                    color = dy < 0 ? 0xffefbe : peach;
                if (v >= ridge) color = 0x63558f;
                if (v >= peak) {
                    color = u < .81 ? 0x42477f : 0x2f3563;
                    if (v < height*.85 && v < peak+1+(x%3)) color = u < .81 ? 0xffd2c0 : 0xab9ad9;
                }
                if (v >= near) color = 0x20294c;
                if (v >= slope) color = panel;
                colors[p] = color;
            }
            fill(x,y,1,1,colors[1]);
            if (colors[0] != colors[1]) text(x,y,"▀",colors[0]);
        }
    }
    for (int i = 0; i < 9; i++) {
        int x = start + 2 + (i*17+5) % (w-start-3);
        int y = (i*5+1) % max(1,height/2);
        if (abs(x-sun) > radius+1 && abs(x-w*88/100) > 2)
            text(x,y,(now()/640+i)%7==0 ? "✦" : "·", i%2 ? white : purple);
    }
    if (start >= 31 && height >= 5) {
        text(3,base-1,"█▀█ ▄▀█ ▀█▀ █ █  ▀█▀ █▀█",mint);
        text(3,base,  "█▀▀ █▀█  █  █▀█   █  █▄█",mint);
        if (height >= 9) {
            text(3,base+2,"█▀█ █ █ █▀▄",white);
            text(3,base+3,"█▀▀ █▀█ █▄▀",white);
        } else text(3,base+1,"P h D   /   DASHBOARD",white,0,true);
    } else text(2,base,"✦  PATH TO PhD",mint,0,true);
}

void Dashboard::paragraph(int x, int y, int width, int lines, const string& value) {
    istringstream words(value);
    string word, line;
    while (lines > 0 && words >> word) {
        if (line.size() + word.size() + 1 > size_t(width) && !line.empty()) {
            text(x,y++,line,white,width);
            lines--;
            line.clear();
        }
        if (!line.empty()) line += " ";
        line += word;
    }
    if (lines > 0) text(x,y,line,white,width);
}

void Dashboard::setupPage() {
    if (page == Welcome) {
        int y = h / 2;
        text(2,y+1,"Where would you like to start?",white,0,true);
        int height = min(7,h-y-5);
        for (int i=0; i<2; i++) {
            int x = i*w/2 + 2;
            int width = w/2 - 3;
            bool on = i == choice;
            fill(x,y+3,width,height,on ? active : panel);
            fill(x,y+3,1,height,on ? mint : raised);
            text(x+3,y+4,on ? "◆   SELECTED" : "◇",on ? mint : quiet);
            text(x+3,y+3+height/2,i ? "Explore a sample" : "Create my profile",white,width-4,true);
            text(x+3,y+height+1,i ? "Try digital design" : "Start with my own info",on ? mint : quiet,width-4);
        }
        if (h>=29) {
            text(2,h-3,"Profile   /   Progress   /   Next steps",quiet);
            text(w-14,h-3,"Session only",quiet);
        }
        text(2,h-1,"← →  Choose       Enter  Start       Q  Quit",quiet);
        return;
    }
    string title = page == Basics ? "01   /   Your profile" :
                   page == Entry ? "02   /   Experience " + to_string(entry+1) + " of " + to_string(entries.size()) :
                   "03   /   Choose your EE focus";
    fill(0,sky,w,1,raised);
    text(2,sky,title,mint,0,true);
    if (page == Focus) {
        const IdealStudent& target = options[choice];
        text(3,body+1,"FOCUS AREAS",purple,0,true);
        text(split+3,body+1,"SKILL CHECKLIST",mint,0,true);
        int visible = max(1,(h-body-4)/2);
        int start = max(0,choice-visible+1);
        for (int i=start; i<min(int(options.size()),start+visible); i++) {
            int y = body+3+2*(i-start);
            if (choice == i) fill(1,y,split-3,1,active);
            text(3,y,choice == i ? "›  " : "   ",mint);
            text(6,y,options[i].getAcademicGoal(),choice == i ? mint : white,split-9);
        }
        for (int i=0; i<target.getSkillCount(); i++)
            text(split+3,body+3+i,"◇  "+target.getSkill(i),white,w-split-5);
        if (!checked.empty() && choice != focus)
            text(2,h-2,"Changing focus resets the current skill checklist.",peach);
        text(2,h-1,"↑ ↓  Choose    Enter  Open dashboard    Esc  Back    Q  Quit",quiet);
        return;
    }
    const string basicLabels[] = {"Name", "Major", "Education level", "School", "Academic goal", "GPA", "Experiences"};
    const string entryLabels[] = {"Title","Organization","Type","Description"};
    const string hints[] = {"Your name", "Electrical Engineering", "Undergraduate", "Your school",
                            "PhD in Electrical Engineering", "Optional, 0 to 4", "How many?  0 to 100"};
    const vector<string>& form = page == Basics ? fields : entries[entry];
    int space = h-body >= 17 ? 2 : 1;
    int y = body+max(1,(h-body-3-int(form.size())*space)/2);
    for (int i=0; i<int(form.size()); i++, y+=space) {
        if (i == field) fill(1,y,w-2,1,active);
        text(3,y,page == Basics ? basicLabels[i] : entryLabels[i],field == i ? mint : quiet,17,true);
        bool type = page == Entry && i == 2;
        string value = form[i];
        if (type) value = "‹  "+value+"  ›";
        if (value.empty()) value = page == Basics ? hints[i] : i == 0 ? "Role or project" : "Optional";
        if (i == field && !type && !form[i].empty()) {
            if (int(value.size()) > w-27) {
                size_t pos = value.size()-(w-30);
                while (pos < value.size() && (value[pos]&0xc0)==0x80) pos++;
                value = "…"+value.substr(pos);
            }
            value += "▏";
        }
        text(21,y,value,form[i].empty() ? quiet : white,w-24);
    }
    if (h >= 24 && page == Basics)
        text(3,h-4,"You can skip GPA and start with zero experiences.",quiet,w-6);
    if (h >= 24 && page == Entry)
        text(3,h-4,"Your experience type determines how it counts toward your goals.",quiet,w-6);
    text(2,h-1,page == Entry && field == 2 ? "← →  Pick type     Enter  Next     Esc  Back" :
         "↑ ↓  Move   Enter  Next   Ctrl+U  Clear   Esc  Back",quiet);
}

void Dashboard::getProfile() {
    text(3,body+1,student.getName(),white,split-6,true);
    text(3,body+2,student.getSchool(),quiet,split-6);
    string labels[] = {"MAJOR","EDUCATION","GOAL","GPA"};
    string values[] = {student.getMajor(), student.getEducationLevel(), student.getAcademicGoal(),
                       student.getGPA()<0 ? "Skipped" : number(student.getGPA())};
    int spacing = h-body >= 19 ? 3 : 2;
    for (int i=0; i<4; i++) {
        int y = body+4+i*spacing;
        text(3,y,labels[i],purple);
        text(3,y+1,values[i].empty() ? "—" : values[i],white,split-6);
    }
    int x = split+3, width = w-x-3;
    int count = student.getExperienceCount();
    text(x,body+1,"EXPERIENCES",mint,0,true);
    if (count) {
        Experience item = student.getExperience(experience);
        text(w-13,body+1,to_string(experience+1)+" / "+to_string(count),quiet);
        text(x,body+3,item.getTitle(),white,width,true);
        text(x,body+4,item.getOrganization()+"  ·  "+item.getType(),blue,width);
        paragraph(x,body+6,width,h-body-13,item.getDescription());
    } else text(x,body+3,"Press E to add an experience.",quiet,width);
    int y = h-7;
    text(x,y,"SKILLS    "+to_string(student.getSkillCount()),mint);
    string names;
    for (int i=0; i<student.getSkillCount(); i++) {
        if (i) names += "  /  ";
        names += student.getSkill(i).getName();
    }
    paragraph(x,y+1,width,3,names.empty() ? "Check your skills on the Progress tab." : names);
}

void Dashboard::meter(int y, const string& label, double actual, double target, int color, double startRatio) {
    bool skipped = actual < 0;
    string value = skipped ? "Skipped" : number(actual)+" / "+number(target);
    int width = split-7;
    text(3,y,label,white,width-int(value.size())-1,true);
    text(3+width-value.size(),y,value,skipped ? quiet : color);
    double ratio = skipped ? 0 : target <= 0 ? 1 : min(1.0,actual/target);
    // Entering the tab animates all bars. A toggle moves only the skills bar.
    if (startingSkillRatio >= 0 && startRatio < 0) startRatio = ratio;
    startRatio = max(0.0, startRatio);
    double remaining = max(0.0, 1 - (now()-changed)/280.0);
    double visible = ratio + (startRatio - ratio)*remaining*remaining;
    int filled = int(round(width*visible));
    text(3,y+1,repeat("━",width),0x33435e);
    text(3,y+1,repeat("━",filled),color);
    if (filled>0) text(2+filled,y+1,ratio==1 && remaining==0 ? "◆" : "●",color);
}

void Dashboard::getProgress() {
    const IdealStudent& target = options[focus];
    int spacing = h-body >= 20 ? 4 : 3;
    int y = body+(h-body >= 18 ? 3 : 1);
    if (h-body >= 18) text(3,body+1,"SAMPLE EE PhD TARGETS",purple,split-6,true);
    meter(y,"GPA",student.getGPA(),target.getGPA(),blue);
    meter(y+spacing,"Research",analyzer.getResearchCount(),target.getResearchCount(),purple);
    meter(y+2*spacing,"Internships",analyzer.getInternshipCount(),target.getInternshipCount(),peach);
    meter(y+3*spacing,"Skills",analyzer.getMatchedSkillCount(),target.getSkillCount(),mint,startingSkillRatio);

    int x = split+3, width = w-x-3;
    int count = target.getSkillCount();
    text(x,body+1,target.getAcademicGoal(),mint,width,true);
    int step = h-body-6 >= 2*count ? 2 : 1;
    for (int i=0; i<count; i++) {
        y = body+3+i*step;
        if (skill == i) {
            fill(split+1,y,w-split-2,1,active);
            text(split+1,y,"▌",mint);
        }
        text(x,y,checked[i] ? "[✓]" : "[ ]",checked[i]?mint:quiet);
        text(x+5,y,target.getSkill(i),i==skill ? white : quiet,width-4,i==skill);
    }
    if (body+3+(count-1)*step < h-5) {
        int percent = 100*analyzer.getMatchedSkillCount()/count;
        text(x,h-5,percent==100 ? "✦  All focus skills matched" : to_string(percent)+"% of focus skills matched",mint,width,true);
        text(x,h-4,"Space to update your skills",quiet,width);
    }
}

void Dashboard::getRecommendations() {
    int count = analyzer.getRecommendationCount();
    if (!count) {
        text(3,body+2,"✦  All checked targets met",mint,0,true);
        text(3,body+4,student.getGPA()<0 ? "GPA was skipped. Press E to add it." :
             "Your profile meets every target in this sample.",white);
        text(3,body+6,"Press F to explore another focus.",quiet);
        return;
    }
    int capacity = (h-body-3)/2;
    int first = max(0,pick-capacity+1);
    text(3,body+1,"NEXT STEPS    "+to_string(pick+1)+" / "+to_string(count),purple,split-6,true);
    for (int i=first; i<min(count,first+capacity); i++) {
        int y = body+3+(i-first)*2;
        Recommendation rec = analyzer.getRecommendation(i);
        if (i==pick) fill(1,y,split-3,1,active);
        text(2,y,i==pick ? "›" : " ",mint);
        text(4,y,"●",rec.getPriority()=="HIGH"?coral:peach);
        text(6,y,rec.getTitle(),i==pick ? white : quiet,split-9,i==pick);
    }
    Recommendation item = analyzer.getRecommendation(pick);
    int x = split+3, width = w-x-3;
    int tone = item.getPriority()=="HIGH" ? coral : peach;
    text(x,body+1,"◆  "+item.getPriority()+" PRIORITY",tone,width,true);
    paragraph(x,body+3,width,2,item.getTitle());
    paragraph(x,body+6,width,h-body-10,item.getMessage());
    bool learn = item.getTitle().find("Learn ")==0;
    text(x,h-4,learn ? "Enter  →  Find this skill" : "Enter  →  View profile",mint,width,true);
}

void Dashboard::draw() {
    fill(-left,-top,columns,rows,night);
    if (w<64 || h<20) {
        text(0,0,"Path to PhD   /   Q to quit",mint);
        text(0,1,"Enlarge terminal to 64 × 20 or more.",white);
        text(0,2,"In VS Code, maximize the terminal panel.",quiet);
        return;
    }
    banner();
    int content = page == Welcome ? h/2 : body;
    fill(0,content,w,h-content-2,panel);
    if (page < Profile) setupPage();
    else {
        string tabs[] = {"1  Profile", "2  Progress", "3  Next steps ("+to_string(analyzer.getRecommendationCount())+")"};
        for (int i=0; i<3; i++) {
            int x = i*w/3;
            bool on = i == page-Profile;
            fill(x,sky,(i+1)*w/3-x,1,on ? mint : raised);
            text(x+2,sky,tabs[i],on ? night : quiet,w/3-2,on);
        }
        fill(split-1,body,1,h-body-2,night);
        if (page == Profile) getProfile();
        if (page == Progress) getProgress();
        if (page == Picks) getRecommendations();
        string help = page == Profile ? "↑↓ Experiences" : page == Progress ? "↑↓ Move  Space Toggle" : "↑↓ Move  Enter View";
        text(1,h-1,"←→ Tabs   "+help+"   E Edit   F Focus   Q Quit",quiet);
        text(2,h-2,(sample ? "SAMPLE   /   " : "")+student.getName()+"   ·   "+options[focus].getAcademicGoal(),blue,w-5);
    }
    if (now()<noticeUntil && !notice.empty()) {
        fill(0,h-2,w,1,active);
        text(2,h-2,notice,page<Profile ? peach : mint,w-4,true);
    }
}
