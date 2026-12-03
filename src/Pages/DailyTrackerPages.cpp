#include "Pages.h"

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
        cout << "================================\n";
        cout << "          DAILY TRACKER\n";
        cout << "================================\n\n";
        cout << "1. Search\n";
        cout << "2. Start Day\n";
        cout << "3. Need to Upsolve\n";
        cout << "4. Return to Main Menu\n\n";
        cout << "--------------------------------\n";
        cout << "             DAYS\n";
        cout << "--------------------------------\n\n";
        vector<string> dates = IndexManager.getDaysIndex().getDates();
        for (int i = 0; i < (int)(dates.size()); i++) {
            cout << i + 5 << ". " << dates[i] << '\n';
        }
        cout << "\n--------------------------------\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            if (daysSearchPage())
                return true;
        }
        else if (choice == 2) {
            if (IndexManager.startDay()) {
                cout << "\nDay added successfully.\n";
            }
            else {
                cout << "\nToday's Day already exists.\n";
            }
        }
        else if (choice == 3) {
            needToUpsolvePage();}
        else if (choice == 4) {
            return true;}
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
        cout << "================================\n";
        cout << "          DAILY TRACKER\n";
        cout << "================================\n\n";
        cout << "             " << day.getDate() << "\n\n";
        cout << "Total Minutes: " << day.getTotalMinutes() << '\n';
        cout << "--------------------------------\n";
        cout << "1. Search\n";
        cout << "2. Add Problem\n";
        cout << "3. Edit Problem\n";
        cout << "4. Return to Previous Page\n";
        cout << "5. Return to Main Menu\n\n";
        cout << "--------------------------------\n";
        cout << "             PROBLEMS\n";
        cout << "--------------------------------\n";
        vector<clsProblem> problems = day.getProblems();
        if (problems.empty()) {
            cout << "No Problems recorded for this day.\n\n";
        }
        for (clsProblem P : problems) {
            cout << "Problem " << P.getId() << "\n";
            cout << "Problem Link: " << P.getLink() << "\n";
            cout << "State: " << P.getState() << "\n";
            if (P.getState() != "Upsolve") {
                cout << "Time (minutes): " << P.getTime() << "\n";
                cout << "Topic: " << P.getTopic() << "\n";
                cout << "Notes: " << P.getNotes() << "\n";
            }
            cout << "--------------------------------\n\n";
        }
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            daySearchPage(date);
        }
        else if (choice == 2) {
            clsNeedToUpsolve upsolve =clsNeedToUpsolveStorage::loadNeedToUpsolve();
            addProblemPage(day, upsolve);
        }
        else if (choice == 3) {
            clsNeedToUpsolve upsolve =clsNeedToUpsolveStorage::loadNeedToUpsolve();
            editProblemPage(day, upsolve);
        }
        else if (choice == 4) {return false;}
        else if (choice == 5) {
            return true;
        }
    }
}
void addProblemPage(clsDay& day, clsNeedToUpsolve& upsolve) {
    clearScreen();
    cout << "================================\n";
    cout << "          ADD PROBLEM\n";
    cout << "================================\n\n";
    string link;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Problem Link: ";
    getline(cin, link);
    cout << "\nChoose Problem State:\n\n";
    cout << "1. Accepted\n";
    cout << "2. Hint\n";
    cout << "3. Upsolve\n\n";
    cout << "Choose an option: ";
    int state;
    cin >> state;
    while (state < 1 || state > 3) {
        cout << "\nInvalid choice. Choose again: ";
        cin >> state;
    }
    if (state == 3) {
        IndexManager.addUpsolveProblem(day, upsolve, link);
        cout << "\nUpsolve Problem added successfully.\n";
        return;
    }
    int time;
    string topic, notes;
    cout << "\nEnter Time (minutes): ";
    cin >> time;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Topic (# if not specified): ";
    getline(cin, topic);
    cout << "Enter Notes (# if not specified): ";
    getline(cin, notes);
    IndexManager.addProblem(day, link, state, time, topic, notes);
    cout << "\nProblem added successfully.\n";
}
void editProblemPage(clsDay& day, clsNeedToUpsolve& upsolve) {
    while (true) {
        clearScreen();
        vector<clsProblem> problems = day.getProblems();
        if (problems.empty()) {
            cout << "\nNo Problems available.\n";
            return;
        }
        cout << "================================\n";
        cout << "          EDIT PROBLEM\n";
        cout << "================================\n\n";
        for (int i = 0; i < (int)(problems.size()); i++) {
            cout << i + 1 << ". " << problems[i].getLink()<< " (" << problems[i].getState() << ")\n";
        }
        cout << "\nChoose a Problem: ";
        int problemChoice;
        cin >> problemChoice;
        if (problemChoice < 1 ||
            problemChoice > (int)(problems.size())) {
            continue;
        }
        int problemId = problems[problemChoice - 1].getId();
        clsProblem* P = day.getProblem(problemId);
        while (true) {
            cout << "\n================================\n";
            cout << "          EDIT PROBLEM\n";
            cout << "================================\n\n";
            cout << "1. Remove\n";
            cout << "2. Edit Problem Time\n";
            cout << "3. Edit Problem Topic\n";
            cout << "4. Edit Problem Notes\n";
            cout << "5. Return to Previous Page\n\n";
            cout << "Choose an option: ";
            int choice;
            cin >> choice;
            if (choice == 5) return;
            if (choice == 1) {
                if (IndexManager.removeProblem(day, upsolve, problemId)) {
                    cout << "\nProblem removed successfully.\n";
                }
                break;
            }else if (choice == 2) {
                if (P->getState() == "Upsolve") {
                    cout << "\nUpsolve Problems do not have Time.\n";
                    continue;
                }
                int time;
                cout << "\nEnter New Time (minutes): ";
                cin >> time;
                IndexManager.editProblemTime(day, problemId, time);
                cout << "\nProblem Time updated successfully.\n";
            }
            else if (choice == 3) {
                if (P->getState() == "Upsolve") {
                    cout << "\nUpsolve Problems do not have Topic.\n";
                    continue;
                }
                string topic;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nEnter New Topic: ";
                getline(cin, topic);
                IndexManager.editProblemTopic(day, problemId, topic);
                cout << "\nProblem Topic updated successfully.\n";
            }
            else if (choice == 4) {
                if (P->getState() == "Upsolve") {
                    cout << "\nUpsolve Problems do not have Notes.\n";
                    continue;
                }
                string notes;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nEnter New Notes: ";
                getline(cin, notes);
                IndexManager.editProblemNotes(day, problemId, notes);
                cout << "\nProblem Notes updated successfully.\n";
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
                 string dateA = a.getDate().substr(6, 4) +a.getDate().substr(3, 2) +a.getDate().substr(0, 2);
                 string dateB = b.getDate().substr(6, 4) +b.getDate().substr(3, 2) +b.getDate().substr(0, 2);
                 if (dateA != dateB) return dateA > dateB;
                 return a.getProblemId() > b.getProblemId();});
        cout << "================================\n";
        cout << "          NEED TO UPSOLVE\n";
        cout << "================================\n\n";
        cout << "1. Return to Main Menu\n\n";
        cout << "--------------------------------\n";
        cout << "Total Problems: " << problems.size() << "\n";
        cout << "--------------------------------\n\n";
        for (int i = 0; i < (int)(problems.size()); i++) {
            clsDay day = clsDayStorage::loadDay(problems[i].getDate());
            clsProblem* P = day.getProblem(problems[i].getProblemId());
            cout << i + 2 << ". " << P->getLink() << '\n';
            cout << "   Date: " << problems[i].getDate() << "\n\n";
        }
        cout << "--------------------------------\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) return;
        if (choice >= 2 && choice - 2 < (int)(problems.size())) {
            clsUpsolveReference selected = problems[choice - 2];
            IndexManager.removeFromNeedToUpsolve(upsolve,selected.getDate(),selected.getProblemId());
            cout << "\nProblem removed from Need to Upsolve.\n";
        }
    }
}
void daySearchPage(string date) {
    clsDayProblemsIndex* index =IndexManager.getDayProblemsIndex(date);
    if (index == nullptr) return;
    clsDaySearchEngine engine(*index);
    while (true) {
        clearScreen();
        cout << "================================\n";
        cout << "           DAY SEARCH\n";
        cout << "================================\n\n";
        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Search Query: ";
        getline(cin, query);
        vector<clsProblemMatch> matches = engine.search(query);
        clsDay day = clsDayStorage::loadDay(date);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        if (matches.empty()) {cout << "No matching Problems found.\n\n";}
        for (int i = 0; i < (int)(matches.size()); i++) {
            clsProblem* P = day.getProblem(matches[i].ProblemID);
            cout << "Problem " << i + 1 << "\n";
            cout << "Problem Link: " << P->getLink() << "\n";
            cout << "State: " << P->getState() << "\n";
            cout << "Time (minutes): " << P->getTime() << "\n";
            cout << "Topic: " << P->getTopic() << "\n";
            cout << "Notes: " << P->getNotes() << "\n";
            cout << "--------------------------------\n";
        }
        cout << "1. Search Again\n";
        cout << "2. Return to Previous\n\n";
        cout << "Choose an option: ";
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
        cout << "================================\n";
        cout << "          GLOBAL SEARCH\n";
        cout << "================================\n\n";
        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Search Query: ";
        getline(cin, query);
        vector<clsDaySearchGroup> results = engine.search(query);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        if (results.empty()) {
            cout << "No matching Problems found.\n\n";
        }
        for (int i = 0; i < (int)(results.size()); i++) {
            cout << i + 1 << ". " << results[i].Date << "\n";
            clsDay day = clsDayStorage::loadDay(results[i].Date);
            for (clsProblemMatch match : results[i].Problems) {
                clsProblem* P = day.getProblem(match.ProblemID);
                cout << "Problem " << P->getId() << "\n";
                cout << "Problem Link: " << P->getLink() << "\n";
                cout << "State: " << P->getState() << "\n";
                if (P->getState() != "Upsolve") {
                    cout << "Time (minutes): " << P->getTime() << "\n";
                    cout << "Topic: " << P->getTopic() << "\n";
                    cout << "Notes: " << P->getNotes() << "\n";
                }
                cout << "--------------------------------\n\n";
            }
        }
        int searchAgain = (int)(results.size()) + 1;
        int returnPrevious = (int)(results.size()) + 2;
        cout << searchAgain << ". Search Again\n";
        cout << returnPrevious << ". Return to Previous\n\n";
        cout << "Choose an option: ";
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
