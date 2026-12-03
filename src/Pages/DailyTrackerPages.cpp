#include "Pages.h"
namespace {
    const int UI_WIDTH = 50;
    string capitalizeFirst(string text) {
        transform(text.begin(), text.end(), text.begin(),
                  [](unsigned char c) { return tolower(c); });
        if (!text.empty()) text[0] = toupper((unsigned char)text[0]);
        return text;
    }

    void uiHeader(const string& title) {
        string text = capitalizeFirst(title);
        int left = (UI_WIDTH - text.size()) / 2;
        int right = UI_WIDTH - text.size() - left;

        cout << "+" << string(UI_WIDTH, '-') << "+\n";
        cout << "|" << string(left, ' ') << text << string(right, ' ') << "|\n";
        cout << "+" << string(UI_WIDTH, '-') << "+\n\n";
    }

    void uiSection(const string& title) {
        string text = capitalizeFirst(title);
        int sectionWidth = text.size() + 4;
        int padding = (UI_WIDTH - sectionWidth) / 2;
        cout << "\n";
        cout << string(padding, ' ') << "+" << string(sectionWidth, '-') << "+\n";
        cout << string(padding, ' ') << "|  " << text << "  |\n";
        cout << string(padding, ' ') << "+" << string(sectionWidth, '-') << "+\n\n";
    }
    void uiOption(const string& number, const string& text) {
        cout << "  [" << number << "]  " << text << '\n';
    }
    void uiPrompt(const string& text = "Choose an option: ") {
        cout << "\n" << string(UI_WIDTH, '-') << "\n\n";
        cout << "  " << text << "> ";
    }
}
// daily tracker pages -------------------------------------------------------------------------------------

bool dailyTrackerPage();
bool dayPage(string date);
void needToUpsolvePage();
void daySearchPage(string date);
bool daysSearchPage();
void addProblemPage(clsDay& day, clsNeedToUpsolve& upsolve);
void editProblemPage(clsDay& day, clsNeedToUpsolve& upsolve);

bool dailyTrackerPage() {
    while (true) {
        clearScreen();
        uiHeader("Daily Tracker");

        uiOption("1", "Search");
        uiOption("2", "Start Day");
        uiOption("3", "Need to Upsolve");
        uiOption("4", "Return to Main Menu");

        vector<string> dates = IndexManager.getDaysIndex().getDates();

        uiSection("Days");

        for (int i = 0; i < (int)(dates.size()); i++) {
            uiOption(to_string(i + 5), dates[i]);
        }

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == 1) {
            if (daysSearchPage())
                return true;
        }
        else if (choice == 2) {
            if (IndexManager.startDay()) {
                cout << "\n  Day added successfully.\n";
            }
            else {
                cout << "\n  Today's Day already exists.\n";
            }
        }
        else if (choice == 3) {
            needToUpsolvePage();
        }
        else if (choice == 4) {
            return true;
        }
        else if (choice >= 5 && choice - 5 < (int)(dates.size())) {
            if (dayPage(dates[choice - 5]))
                return true;
        }
    }
}

bool dayPage(string date) {
    while (true) {
        clearScreen();
        clsDay day = clsDayStorage::loadDay(date);
        uiHeader(day.getDate());
        cout << "  Total Minutes: " << day.getTotalMinutes() << "\n";

        uiOption("1", "Search");
        uiOption("2", "Add Problem");
        uiOption("3", "Edit Problem");
        uiOption("4", "Return to Previous Page");
        uiOption("5", "Return to Main Menu");

        vector<clsProblem> problems = day.getProblems();

        uiSection("Problems");

        if (problems.empty()) {
            cout << "  No Problems recorded for this day.\n";
        }
        for (clsProblem P : problems) {
            uiSection("Problem " + to_string(P.getId()));
            cout << "  Problem Link: " << P.getLink() << '\n';
            cout << "  State: " << P.getState() << '\n';
            if (P.getState() != "Upsolve") {
                cout << "  Time (minutes): " << P.getTime() << '\n';
                cout << "  Topic: " << P.getTopic() << '\n';
                cout << "  Notes: " << P.getNotes() << '\n';
            }
            cout << '\n';
        }

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == 1) {
            daySearchPage(date);
        }
        else if (choice == 2) {
            clsNeedToUpsolve upsolve =
                clsNeedToUpsolveStorage::loadNeedToUpsolve();

            addProblemPage(day, upsolve);
        }
        else if (choice == 3) {
            clsNeedToUpsolve upsolve =
                clsNeedToUpsolveStorage::loadNeedToUpsolve();

            editProblemPage(day, upsolve);
        }
        else if (choice == 4) {
            return false;
        }
        else if (choice == 5) {
            return true;
        }
    }
}

void addProblemPage(clsDay& day, clsNeedToUpsolve& upsolve) {
    clearScreen();
    uiHeader("Add Problem");

    string link;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "  Enter Problem Link: ";
    getline(cin, link);

    uiSection("Problem State");

    uiOption("1", "Accepted");
    uiOption("2", "Hint");
    uiOption("3", "Upsolve");

    uiPrompt("Choose problem state: ");

    int state;
    cin >> state;

    while (state < 1 || state > 3) {
        cout << "\n  Invalid choice. Choose again: ";
        cin >> state;
    }

    if (state == 3) {
        IndexManager.addUpsolveProblem(day, upsolve, link);
        cout << "\n  Upsolve Problem added successfully.\n";
        return;
    }

    int time;
    string topic, notes;

    cout << "\n  Enter Time (minutes): ";
    cin >> time;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "  Enter Topic (# if not specified): ";
    getline(cin, topic);

    cout << "  Enter Notes (# if not specified): ";
    getline(cin, notes);

    IndexManager.addProblem(day, link, state, time, topic, notes);

    cout << "\n  Problem added successfully.\n";
}

void editProblemPage(clsDay& day, clsNeedToUpsolve& upsolve) {
    while (true) {
        clearScreen();

        vector<clsProblem> problems = day.getProblems();

        if (problems.empty()) {
            cout << "\n  No Problems available.\n";
            return;
        }

        uiHeader("Edit Problem");

        for (int i = 0; i < (int)(problems.size()); i++) {
            uiOption(
                to_string(i + 1),
                problems[i].getLink() + " (" + problems[i].getState() + ")"
            );
        }

        uiPrompt("Choose a problem: ");

        int problemChoice;
        cin >> problemChoice;

        if (problemChoice < 1 ||
            problemChoice > (int)(problems.size())) {
            continue;
        }

        int problemId = problems[problemChoice - 1].getId();
        clsProblem* P = day.getProblem(problemId);

        while (true) {
            uiSection("Edit Problem");

            uiOption("1", "Remove");
            uiOption("2", "Edit Problem Time");
            uiOption("3", "Edit Problem Topic");
            uiOption("4", "Edit Problem Notes");
            uiOption("5", "Return to Previous Page");

            uiPrompt();

            int choice;
            cin >> choice;

            if (choice == 5) return;

            if (choice == 1) {
                if (IndexManager.removeProblem(day, upsolve, problemId)) {
                    cout << "\n  Problem removed successfully.\n";
                }
                break;
            }
            else if (choice == 2) {
                if (P->getState() == "Upsolve") {
                    cout << "\n  Upsolve Problems do not have Time.\n";
                    continue;
                }

                int time;

                cout << "\n  Enter New Time (minutes): ";
                cin >> time;

                IndexManager.editProblemTime(day, problemId, time);

                cout << "\n  Problem Time updated successfully.\n";
            }
            else if (choice == 3) {
                if (P->getState() == "Upsolve") {
                    cout << "\n  Upsolve Problems do not have Topic.\n";
                    continue;
                }

                string topic;

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "\n  Enter New Topic: ";
                getline(cin, topic);

                IndexManager.editProblemTopic(day, problemId, topic);

                cout << "\n  Problem Topic updated successfully.\n";
            }
            else if (choice == 4) {
                if (P->getState() == "Upsolve") {
                    cout << "\n  Upsolve Problems do not have Notes.\n";
                    continue;
                }

                string notes;

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "\n  Enter New Notes: ";
                getline(cin, notes);

                IndexManager.editProblemNotes(day, problemId, notes);

                cout << "\n  Problem Notes updated successfully.\n";
            }
        }
    }
}

void needToUpsolvePage() {
    clsNeedToUpsolve upsolve =
        clsNeedToUpsolveStorage::loadNeedToUpsolve();

    while (true) {
        clearScreen();

        vector<clsUpsolveReference> problems = upsolve.getProblems();

        sort(problems.begin(), problems.end(),
             [](clsUpsolveReference a, clsUpsolveReference b) {
                 string dateA = a.getDate().substr(6, 4) +
                                a.getDate().substr(3, 2) +
                                a.getDate().substr(0, 2);

                 string dateB = b.getDate().substr(6, 4) +
                                b.getDate().substr(3, 2) +
                                b.getDate().substr(0, 2);

                 if (dateA != dateB) return dateA > dateB;

                 return a.getProblemId() > b.getProblemId();
             });

        uiHeader("Need to Upsolve");

        uiOption("1", "Return to Main Menu");

        uiSection("Pending Problems");

        cout << "  Total Problems: " << problems.size() << "\n\n";

        for (int i = 0; i < (int)(problems.size()); i++) {
            clsDay day = clsDayStorage::loadDay(problems[i].getDate());

            clsProblem* P = day.getProblem(problems[i].getProblemId());

            uiOption(to_string(i + 2), P->getLink());

            cout << "       Date: " << problems[i].getDate() << "\n\n";
        }

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == 1) return;

        if (choice >= 2 && choice - 2 < (int)(problems.size())) {
            clsUpsolveReference selected = problems[choice - 2];

            IndexManager.removeFromNeedToUpsolve(
                upsolve,
                selected.getDate(),
                selected.getProblemId()
            );

            cout << "\n  Problem removed from Need to Upsolve.\n";
        }
    }
}

void daySearchPage(string date) {
    clsDayProblemsIndex* index =
        IndexManager.getDayProblemsIndex(date);

    if (index == nullptr) return;

    clsDaySearchEngine engine(*index);

    while (true) {
        clearScreen();
        uiHeader("Day Search");

        string query;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        uiPrompt("Enter search query: ");
        getline(cin, query);

        vector<clsProblemMatch> matches = engine.search(query);

        clsDay day = clsDayStorage::loadDay(date);

        uiSection("Search Results");

        if (matches.empty()) {
            cout << "  No matching Problems found.\n\n";
        }

        for (int i = 0; i < (int)(matches.size()); i++) {
            clsProblem* P = day.getProblem(matches[i].ProblemID);

            uiSection("Problem " + to_string(i + 1));

            cout << "  Problem Link: " << P->getLink() << '\n';
            cout << "  State: " << P->getState() << '\n';
            cout << "  Time (minutes): " << P->getTime() << '\n';
            cout << "  Topic: " << P->getTopic() << '\n';
            cout << "  Notes: " << P->getNotes() << "\n\n";
        }

        uiOption("1", "Search Again");
        uiOption("2", "Return to Previous");

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == 1) continue;
        if (choice == 2) return;
    }
}

bool daysSearchPage() {
    clsDaysSearchEngine engine(IndexManager);

    while (true) {
        clearScreen();
        uiHeader("Global Search");

        string query;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        uiPrompt("Enter search query: ");
        getline(cin, query);

        vector<clsDaySearchGroup> results = engine.search(query);

        uiSection("Search Results");

        if (results.empty()) {
            cout << "  No matching Problems found.\n\n";
        }

        for (int i = 0; i < (int)(results.size()); i++) {
            uiOption(to_string(i + 1), results[i].Date);

            clsDay day = clsDayStorage::loadDay(results[i].Date);

            for (clsProblemMatch match : results[i].Problems) {
                clsProblem* P = day.getProblem(match.ProblemID);

                uiSection("Problem " + to_string(P->getId()));

                cout << "  Problem Link: " << P->getLink() << '\n';
                cout << "  State: " << P->getState() << '\n';

                if (P->getState() != "Upsolve") {
                    cout << "  Time (minutes): " << P->getTime() << '\n';
                    cout << "  Topic: " << P->getTopic() << '\n';
                    cout << "  Notes: " << P->getNotes() << '\n';
                }

                cout << '\n';
            }
        }

        int searchAgain = (int)(results.size()) + 1;
        int returnPrevious = (int)(results.size()) + 2;

        uiOption(to_string(searchAgain), "Search Again");
        uiOption(to_string(returnPrevious), "Return to Previous");

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == searchAgain) continue;
        if (choice == returnPrevious) return false;

        if (choice >= 1 && choice <= (int)(results.size())) {
            if (dayPage(results[choice - 1].Date))
                return true;

            return false;
        }
    }
}

//-----------------------------------------------------------------------------------------