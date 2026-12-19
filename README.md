# Path-to-PhD
CIS 25 Major Project 2026 Fall

## Interactive dashboard

From the project folder in a Linux x86-64 GitHub Codespace, maximize the terminal and run `make run`. Use at least 64 columns and 20 rows. The first build uses npm to download OpenTUI 0.9.19, then g++ links the C++11 program to its native library. The build stays in `.build/`.

Use `make demo` to start with a sample student or `make text` for the original prompts. The profile lives in memory for this session.

| Keys | Action |
| --- | --- |
| Left / Right or 1 / 2 / 3 | Switch between Profile, Progress and Next steps |
| Up / Down | Browse experiences, skills or recommendations |
| Space | Toggle the highlighted skill and recalculate recommendations |
| Enter | Confirm an entry or follow a recommendation to its tab |
| E / F | Edit the profile or choose an EE focus. Changing focus resets the skill checklist. |
| Esc / Q | Go back during setup or quit from the dashboard |

Try checking Timing analysis in the digital design demo. The skill count goes from two to three, and the matching recommendation disappears.

## Class diagram

```mermaid
classDiagram
    direction TB
    class Student {
        -string name
        -string major
        -string education
        -string school
        -string academicGoal
        -static const int size
        -Experience* experiences
        -int experienceCapacity
        -Skill skills[size]
        -Opportunities opportunity[size]
        -int experienceCount
        -int skillCount
        -int opportunityCount
        +Student()
        +Student(string name, string major, string educationlevel, int experienceCapacity)
        +~Student()
        +Student(const Student& other) deleted
        +operator=(const Student& other) deleted
        +getName() string
        +getMajor() string
        +getEducationLevel() string
        +getSchool() string
        +getAcademicGoal() string
        +setName(string name) void
        +setMajor(string major) void
        +setEducationLevel(string education) void
        +setSchool(string school) void
        +setAcademicGoal(string academicGoal) void
        +getExperienceCount() int
        +getExperienceCapacity() int
        +getExperience(int index) Experience
        +addExperience(Experience experience) bool
        +editExperience(int index, Experience experience) bool
        +removeExperience(int index) bool
        +clearExperiences() void
        +getSkillCount() int
        +getSkill(int index) Skill
        +addSkill(Skill skill) bool
        +editSkill(int index, Skill skill) bool
        +removeSkill(int index) bool
        +clearSkills() void
        +getOpportunityCount() int
        +getOpportunity(int index) Opportunities
        +addOpportunity(Opportunities opportunity) bool
        +editOpportunity(int index, Opportunities opportunity) bool
        +removeOpportunity(int index) bool
        +clearOpportunities() void
        +displayProfile() void
    }
    class Experience {
        -int id
        -string title
        -string organization
        -string type
        -string description
        +Experience()
        +getId() int
        +getTitle() string
        +getOrganization() string
        +getType() string
        +getDescription() string
        +setId(int id) void
        +setTitle(string title) void
        +setOrganization(string organization) void
        +setType(string type) void
        +setDescription(string description) void
        +displayExperience() void
    }
    class Skill {
        -int id
        -string name
        -string category
        -string level
        -int experienceId
        +Skill()
        +getId() int
        +getName() string
        +getCategory() string
        +getLevel() string
        +getExperienceId() int
        +setId(int id) void
        +setName(string name) void
        +setCategory(string category) void
        +setLevel(string level) void
        +setExperienceId(int experienceId) void
        +displaySkill() void
    }
    class Opportunities {
        -int id
        -string title
        -string organization
        -string type
        -string educationLevel
        -string requirements
        -string deadline
        -string link
        -string status
        +Opportunities()
        +getId() int
        +getTitle() string
        +getOrganization() string
        +getType() string
        +getEducationLevel() string
        +getRequirements() string
        +getDeadline() string
        +getLink() string
        +getStatus() string
        +setId(int id) void
        +setTitle(string title) void
        +setOrganization(string organization) void
        +setType(string type) void
        +setEducationLevel(string educationLevel) void
        +setRequirements(string requirements) void
        +setDeadline(string deadline) void
        +setLink(string link) void
        +setStatus(string status) void
        +displayOpportunity() void
    }
    Student "1" *-- "0..*" Experience : experiences
    Student "1" *-- "0..10" Skill : skills
    Student "1" *-- "0..10" Opportunities : opportunity
```

```mermaid
classDiagram
    direction TB
    class Student
    class ProfileAnalyzer {
        -static const int size
        -Recommendation recommendations[size]
        -int recommendationCount
        +analyzeProfile(const Student& student) void
        +checkExperiences(const Student& student) void
        +checkSkills(const Student& student) void
        +checkDeadlines(const Student& student) void
        +getRecommendationCount() int
        +getRecommendation(int index) Recommendation
        +addRecommendation(Recommendation recommendation) bool
        +displayRecommendations() void
        +clearRecommendations() void
    }
    class Recommendation {
        -string message
        -string priority
        +Recommendation()
        +Recommendation(string message, string priority)
        +getMessage() string
        +getPriority() string
        +setMessage(string message) void
        +setPriority(string priority) void
        +displayRecommendation() void
    }
    ProfileAnalyzer ..> Student : analyzes
    ProfileAnalyzer "1" *-- "0..20" Recommendation : recommendations
```

```mermaid
classDiagram
    direction TB
    class Student
    class Opportunities
    class ResearchDatabase {
        -static const int size
        -Opportunities opportunities[size]
        -int opportunityCount
        +getOpportunityCount() int
        +getOpportunity(int index) Opportunities
        +addOpportunity(Opportunities opportunity) bool
        +editOpportunity(int index, Opportunities opportunity) bool
        +removeOpportunity(int index) bool
        +clearOpportunities() void
        +displayOpportunities() void
        +displayRelevant(string educationLevel) void
    }
    class FileManager {
        -string studentFile
        -string experienceFile
        -string skillFile
        -string opportunityFile
        -string researchFile
        +saveStudent(const Student& student) bool
        +loadStudent(Student& student) bool
        +saveResearch(const ResearchDatabase& database) bool
        +loadResearch(ResearchDatabase& database) bool
    }
    ResearchDatabase "1" *-- "0..100" Opportunities : opportunities
    FileManager ..> Student : saves and loads
    FileManager ..> ResearchDatabase : saves and loads
```
