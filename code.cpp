#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <limits>
#include <conio.h>
#include <windows.h>
using namespace std;

// ######################### Constants ##########################
const int MAX_USERS = 500;
const int MAX_QUESTIONS = 200;
const int MAX_QUIZZES = 200;
const int MAX_ASSIGNMENTS = 500;

// ########################## Structures ########################
struct Admin {
    string id, name, contact, email, password;
};
struct Teacher {
    string id, name, subject, contact, email, password;
};
struct Student {
    string regNo, name, contact, email, password;
    char section;
};

struct Question {
    string text;
    string options[4];
    int correctIndex; // 0-3
};

struct Quiz {
    string quizId;
    string title;
    string subject;
    string teacherId;
    string description;
    int questionCount;
    int timerSeconds; // per-question timer (0 = no timer)
};

struct Assignment {
    string quizId;
    char classSection; // e.g., 'A'
    string teacherId;
};

struct Result {
    string regNo;
    string quizId;
    int score;
    int total;
    string timestamp;
};

// ########################## Forward Declarations ##########################
void login();
void adminLogin();
void teacherLogin();
void studentLogin();

void adminDashboard();
void teacherDashboard(const string& teacherId);
void studentDashboard(const string& regNo);

void a_updateInfo();
void t_updateInfo(const string& teacherId);
void s_updateInfo(const string& regNo);

void registerUser();
void a_register();
void t_register();
void s_register();

void generateCredentialsMenu();

void addUser();
void removeUser();
void searchUser();

void createQuiz(const string& teacherId);
void saveQuiz(const Quiz& quiz, Question questions[], int count);
bool loadQuizById(const string& quizId, Quiz& quiz, Question questions[], int& count);
void editQuiz(const string& teacherId);
void assignQuizToClass(const string& teacherId);
void viewClassResults(const string& teacherId);
void viewStudentResultsByTeacher(const string& teacherId);

void viewAssignedQuizzes(const char section);
void takeQuiz(const string& regNo);
void submitQuizResult(const string& regNo, const string& quizId, int score, int total);
void viewStudentGrades(const string& regNo);

void logout();

bool safeReadInt(int& x);
void clearInput();
string nowTimestamp();
string genPassword(int length = 8);
int randint(int lo, int hi);

// ########################## Helpers ##########################
bool safeReadInt(int& x) {
    if (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    return true;
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string nowTimestamp() {
    time_t t = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d_%H:%M:%S", localtime(&t));
    return string(buf);
}

string genPassword(int length) {
    string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    string p;
    srand((unsigned)time(nullptr));
    for (int i = 0; i < length; i++){
        p += chars[rand() % chars.size()];
    }
    return p;
}

int randint(int lo, int hi) {
    return lo + rand() % (hi - lo + 1);
}

// ########################## Login ##########################
void login() {
    int choice;
    while (true){
        cout << "\nLogin to:\n1. ADMIN\n2. TEACHER\n3. STUDENT\nChoice: ";
        if (!safeReadInt(choice)){
            cout << "Invalid input! Enter a number.\n";
            continue;
        }
        switch (choice){
            case 1: 
            adminLogin(); 
            return;
            case 2: 
            teacherLogin(); 
            return;
            case 3: 
            studentLogin(); 
            return;
            default: 
            cout << "Invalid choice! Try again.\n"; 
            break;
        }
    }
}

void adminLogin() {
    string id, pass;
    cout << "Admin ID: "; 
    cin >> id;
    cout << "Password: "; 
    cin >> pass;

    ifstream f("a_login.txt");
    string fid, fpass;
    bool ok = false;
    while (f >> fid >> fpass){
        if (fid == id && fpass == pass){ 
            ok = true; 
            break; 
        }
    }
    f.close();

    if (ok){
        adminDashboard();
    }
    else{ 
        cout << "Invalid admin credentials.\n"; login(); 
    }
}

void teacherLogin() {
    string id, pass;
    cout << "Teacher ID: "; 
    cin >> id;
    cout << "Password: "; 
    cin >> pass;

    ifstream f("t_login.txt");
    string fid, fpass;
    bool ok = false;
    while (f >> fid >> fpass){
        if (fid == id && fpass == pass){ 
            ok = true; 
            break; 
        }
    }
    f.close();

    if (ok){ 
        teacherDashboard(id);
    }
    else{ 
        cout << "Invalid teacher credentials.\n"; login(); 
    }
}

void studentLogin() {
    string reg, pass;
    cout << "Student Reg No: "; 
    cin >> reg;
    cout << "Password: "; 
    cin >> pass;

    ifstream f("s_login.txt");
    string freg, fpass;
    bool ok = false;
    while (f >> freg >> fpass){
        if (freg == reg && fpass == pass){ 
            ok = true; break; 
        }
    }
    f.close();

    if (ok){
        studentDashboard(reg);
    }
    else{ 
        cout << "Invalid student credentials.\n"; login(); 
    }
}

// ########################## Dashboards ##########################
void adminDashboard() {
    int c;
    while (true) {
        cout << "\nAdmin Menu:\n1. Update info\n2. Register user\n3. Generate user credentials\n4. Add user (full profile)\n5. Remove user\n6. Search user\n7. Logout\nChoice: ";
        if (!safeReadInt(c)){ 
            cout << "Enter a number.\n"; 
            continue; 
        }

        switch (c) {
            case 1: 
            a_updateInfo(); 
            break;
            case 2: 
            registerUser(); 
            break;
            case 3: 
            generateCredentialsMenu(); 
            break;
            case 4: 
            addUser(); 
            break;
            case 5: 
            removeUser(); 
            break;
            case 6: 
            searchUser(); 
            break;
            case 7: 
            logout(); 
            return;
            default: 
            cout << "Invalid choice.\n";
        }
    }
}

void teacherDashboard(const string& teacherId) {
    int c;
    while (true) {
        cout << "\nTeacher Menu:\n1. Update info\n2. Create quiz\n3. Edit existing quiz\n4. Assign quiz to class\n5. View class results\n6. View student results\n7. Logout\nChoice: ";
        if (!safeReadInt(c)){ 
            cout << "Enter a number.\n"; 
            continue; 
        }
        switch (c) {
            case 1: 
            t_updateInfo(teacherId); 
            break;
            case 2: 
            createQuiz(teacherId); 
            break;
            case 3: 
            editQuiz(teacherId); 
            break;
            case 4: 
            assignQuizToClass(teacherId); 
            break;
            case 5: 
            viewClassResults(teacherId); 
            break;
            case 6: 
            viewStudentResultsByTeacher(teacherId); 
            break;
            case 7: 
            logout(); 
            return;
            default: cout << "Invalid choice.\n";
        }
    }
}

void studentDashboard(const string& regNo) {
    // Load student's section for assigned quizzes
    ifstream sf("students.txt");
    Student s;
    char section = 'A';
    while (sf >> s.regNo >> s.name >> s.section >> s.contact >> s.email >> s.password) {
        if (s.regNo == regNo){ 
            section = s.section; 
            break; 
        }
    }
    sf.close();

    int c;
    while (true) {
        cout << "\nStudent Menu:\n"
             << "1. Update info\n"
             << "2. View assigned quizzes\n"
             << "3. Take quiz\n"
             << "4. View grades\n"
             << "5. Logout\n"
             << "Choice: ";
        if (!safeReadInt(c)){ 
            cout << "Enter a number.\n"; 
            continue; 
        }
        switch (c) {
            case 1: 
            s_updateInfo(regNo); 
            break;
            case 2: 
            viewAssignedQuizzes(section); 
            break;
            case 3: 
            takeQuiz(regNo); 
            break;
            case 4: 
            viewStudentGrades(regNo); 
            break;
            case 5: 
            logout(); 
            return;
            default: 
            cout << "Invalid choice.\n";
        }
    }
}

// ########################## Update Info ##########################
void a_updateInfo() {
    string id;
    cout << "Enter Admin ID to update: "; 
    cin >> id;

    Admin arr[MAX_USERS]; 
    int n = 0;
    ifstream f("admins.txt");
    while (f >> arr[n].id >> arr[n].name >> arr[n].contact >> arr[n].email >> arr[n].password){
        n++;
    }
    f.close();

    bool found = false;
    string npass;
    for (int i = 0; i < n; i++) {
        if (arr[i].id == id) {
            found = true;
            cout << "New name: "; 
            cin >> arr[i].name;
            cout << "New contact: "; 
            cin >> arr[i].contact;
            cout << "New email: "; 
            cin >> arr[i].email;
            cout << "New password: "; 
            cin >> arr[i].password;
            npass=arr[i].password;
            break;
        }
    }
    if (!found){ 
        cout << "Admin not found.\n"; 
        return; 
    }

    ofstream out("admins.txt");
    for (int i = 0; i < n; i++){
        out << arr[i].id << " " << arr[i].name << " " << arr[i].contact << " "<< arr[i].email << " " << arr[i].password << "\n";
    }
    out.close();

    // Update login file too
    ifstream lf("a_login.txt");
    string lid[MAX_USERS], lpass[MAX_USERS]; 
    int ln = 0;
    while (lf >> lid[ln] >> lpass[ln]){
        ln++;
    }
    lf.close();
    for (int i = 0; i < ln; i++){
        if (lid[i] == id){
            lpass[i] = npass; // simple pass sync
            }
        }
    ofstream lout("a_login.txt");
    for (int i = 0; i < ln; i++){
        lout << lid[i] << " " << lpass[i] << "\n";
    }
    lout.close();

    cout << "Admin info updated.\n";
}

void t_updateInfo(const string& teacherId) {
    Teacher arr[MAX_USERS]; 
    int n = 0;
    ifstream f("teachers.txt");
    while (f >> arr[n].id >> arr[n].name >> arr[n].subject >> arr[n].contact >> arr[n].email >> arr[n].password){
        n++;
    }
    f.close();

    bool found = false;
    string npass;
    for (int i = 0; i < n; i++) {
        if (arr[i].id == teacherId) {
            found = true;
            cout << "New name: "; 
            cin >> arr[i].name;
            cout << "New subject: "; 
            cin >> arr[i].subject;
            cout << "New contact: "; 
            cin >> arr[i].contact;
            cout << "New email: "; 
            cin >> arr[i].email;
            cout << "New password: "; 
            cin >> arr[i].password;
            npass=arr[i].password;
            break;
        }
    }
    if (!found){ 
        cout << "Teacher not found.\n"; 
        return; 
    }

    ofstream out("teachers.txt");
    for (int i = 0; i < n; i++){
        out << arr[i].id << " " << arr[i].name << " " << arr[i].subject << " "<< arr[i].contact << " " << arr[i].email << " " << arr[i].password << "\n";
    }
    out.close();

    // Update login file
    ifstream lf("t_login.txt");
    string lid[MAX_USERS], lpass[MAX_USERS]; 
    int ln = 0;
    while (lf >> lid[ln] >> lpass[ln]){
        ln++;
    }
    lf.close();
    for (int i = 0; i < ln; i++) {
    if (lid[i] == teacherId) {
    lpass[i] = npass;
    }
    }
    ofstream lout("t_login.txt");
    for (int i = 0; i < ln; i++) {
    lout << lid[i] << " " << lpass[i] << "\n";
    }
    lout.close();

    cout << "Teacher info updated.\n";
}

void s_updateInfo(const string& regNo) {
    Student arr[MAX_USERS]; 
    int n = 0;
    ifstream f("students.txt");
    while (f >> arr[n].regNo >> arr[n].name >> arr[n].section >> arr[n].contact >> arr[n].email >> arr[n].password) {
    n++;
    }
    f.close();

    bool found = false;
    string npass;
    for (int i = 0; i < n; i++) {
        if (arr[i].regNo == regNo) {
            found = true;
            cout << "New name: "; 
            cin >> arr[i].name;
            cout << "New section (char): "; 
            cin >> arr[i].section;
            cout << "New contact: "; 
            cin >> arr[i].contact;
            cout << "New email: "; 
            cin >> arr[i].email;
            cout << "New password: "; 
            cin >> arr[i].password;
            npass=arr[i].password;
            break;
        }
    }
    if (!found){ 
        cout << "Student not found.\n"; 
        return; 
    }

    ofstream out("students.txt");
    for (int i = 0; i < n; i++){
        out << arr[i].regNo << " " << arr[i].name << " " << arr[i].section << " "<< arr[i].contact << " " << arr[i].email << " " << arr[i].password << "\n";
    }
    out.close();

    // Update login file
    ifstream lf("s_login.txt");
    string lid[MAX_USERS], lpass[MAX_USERS]; 
    int ln = 0;
    while (lf >> lid[ln] >> lpass[ln]) {
        ln++;
    }
    lf.close();
    for (int i = 0; i < ln; i++) {
        if (lid[i] == regNo){ 
            lpass[i] = npass;
        }
    }
    ofstream lout("s_login.txt");
    for (int i = 0; i < ln; i++){ 
        lout << lid[i] << " " << lpass[i] << "\n";
    }
    lout.close();

    cout << "Student info updated.\n";
}

// ########################## Registration & Credentials ##########################
void registerUser() {
    int c;
    cout << "Register:\n1. Admin\n2. Teacher\n3. Student\nChoice: ";
    if (!safeReadInt(c)){ 
        cout << "Enter a number.\n"; 
        return; 
    }
    switch (c) {
        case 1: 
        a_register(); 
        break;
        case 2: 
        t_register(); 
        break;
        case 3: 
        s_register(); 
        break;
        default: 
        cout << "Invalid choice.\n";
    }
}

void a_register() {
    Admin a;
    cout << "Admin ID: "; 
    cin >> a.id;
    cout << "Name: "; 
    cin >> a.name;
    cout << "Contact: "; 
    cin >> a.contact;
    cout << "Email: "; 
    cin >> a.email;
    cout << "Password: "; 
    cin >> a.password;

    ofstream pf("admins.txt", ios::app);
    pf << a.id << " " << a.name << " " << a.contact << " " << a.email << " " << a.password << "\n";
    pf.close();

    ofstream lf("a_login.txt", ios::app);
    lf << a.id << " " << a.password << "\n";
    lf.close();

    cout << "Admin registered.\n";
}

void t_register() {
    Teacher t;
    cout << "Teacher ID: "; 
    cin >> t.id;
    cout << "Name: "; 
    cin >> t.name;
    cout << "Subject: "; 
    cin >> t.subject;
    cout << "Contact: "; 
    cin >> t.contact;
    cout << "Email: "; 
    cin >> t.email;
    cout << "Password: "; 
    cin >> t.password;

    ofstream pf("teachers.txt", ios::app);
    pf << t.id << " " << t.name << " " << t.subject << " " << t.contact << " " << t.email << " " << t.password << "\n";
    pf.close();

    ofstream lf("t_login.txt", ios::app);
    lf << t.id << " " << t.password << "\n";
    lf.close();

    cout << "Teacher registered.\n";
}

void s_register() {
    Student s;
    cout << "Reg No: "; 
    cin >> s.regNo;
    cout << "Name: "; 
    cin >> s.name;
    cout << "Section (char): "; 
    cin >> s.section;
    cout << "Contact: "; 
    cin >> s.contact;
    cout << "Email: "; 
    cin >> s.email;
    cout << "Password: "; 
    cin >> s.password;

    ofstream pf("students.txt", ios::app);
    pf << s.regNo << " " << s.name << " " << s.section << " " << s.contact << " " << s.email << " " << s.password << "\n";
    pf.close();

    ofstream lf("s_login.txt", ios::app);
    lf << s.regNo << " " << s.password << "\n";
    lf.close();

    cout << "Student registered.\n";
}

void generateCredentialsMenu() {
    int c;
    cout <<"Generate credentials for:\n1. Admin\n2. Teacher\n3. Student\nChoice: ";
    if (!safeReadInt(c)) { 
        cout << "Enter a number.\n"; 
        return;
    }
    string id , pass;
    switch (c) {
        case 1:
            cout << "Admin ID: "; 
            cin >> id;
            pass = genPassword();
            cout << "Generated password: " << pass << "\n";
            // append/update a_login.txt
            {
                ofstream lf("a_login.txt", ios::app); 
                lf << id << " " << pass << "\n"; 
            }
            break;
        case 2:
            cout << "Teacher ID: "; 
            cin >> id;
            pass = genPassword();
            cout << "Generated password: " << pass << "\n";
            {
                ofstream lf("t_login.txt", ios::app); 
                lf << id << " " << pass << "\n"; 
            }
            break;
        case 3:
            cout << "Student Reg No: "; 
            cin >> id;
            pass = genPassword();
            cout << "Generated password: " << pass << "\n";
            {
                ofstream lf("s_login.txt", ios::app); 
                lf << id << " " << pass << "\n"; 
            }
            break;
        default: 
            cout << "Invalid choice.\n";
    }
    pass = "";
}

// ########################## Admin: Add/Remove/Search ##########################
void addUser() {
    int c;
    cout << "Add user:\n1. Admin\n2. Teacher\n3. Student\nChoice: ";
    if (!safeReadInt(c)) { 
        cout << "Enter a number.\n"; 
        return; 
    }
    if (c == 1){ 
    a_register();
    }
    else if (c == 2){
    t_register();
    }
    else if (c == 3){ 
    s_register();
    }
    else{ 
    cout << "Invalid choice.\n";
    }
}

void removeUser() {
    int role;
    cout << "Remove user:\n1. Admin\n2. Teacher\n3. Student\nChoice: ";
    if (!safeReadInt(role)) { 
        cout << "Enter a number.\n"; 
        return; 
    }

    string id;
    cout << "Enter ID/RegNo to remove: "; 
    cin >> id;

    // remove from profile + login files
    string pfile, lfile;
    if (role == 1) { 
        pfile = "admins.txt"; 
        lfile = "a_login.txt"; 
    }
    else if (role == 2) { 
        pfile = "teachers.txt"; 
        lfile = "t_login.txt"; 
    }
    else if (role == 3) { 
        pfile = "students.txt"; 
        lfile = "s_login.txt"; 
    }
    else { 
        cout << "Invalid role.\n"; 
        return; 
    }

    // Load and rewrite profile file
    string lines[MAX_USERS]; int n = 0;
    {
        ifstream f(pfile);
        string line;
        while (getline(f, line)){
            lines[n++] = line;
        }
        f.close();
    }
    {
        ofstream out(pfile);
        for (int i = 0; i < n; i++) {
            if (lines[i].find(id + " ") == 0) {
                continue; // skip matching line
            }
            out << lines[i] << "\n";
        }
        out.close();
    }
    // login file
    n = 0;
    {
        ifstream f(lfile);
        string line;
        while (getline(f, line)) {
            lines[n++] = line;
        }
        f.close();
    }
    {
        ofstream out(lfile);
        for (int i = 0; i < n; i++) {
            if (lines[i].find(id + " ") == 0){
                continue;
            }
            out << lines[i] << "\n";
        }
        out.close();
    }
    cout << "User removed if existed.\n";
}

void searchUser() {
    int role;
    cout << "Search in:\n1. Admins\n2. Teachers\n3. Students\nChoice: ";
    if (!safeReadInt(role)) { 
        cout << "Enter a number.\n"; 
        return; 
    }
    string id;
    cout << "Enter ID/RegNo: "; cin >> id;

    string pfile;
    if (role == 1) {
        pfile = "admins.txt";
    }
    else if (role == 2) {
        pfile = "teachers.txt";
    }
    else if (role == 3) {
        pfile = "students.txt";
    }
    else { 
        cout << "Invalid role.\n"; 
        return; 
    }

    ifstream f(pfile);
    string line; bool found = false;
    while (getline(f, line)) {
        if (line.find(id + " ") == 0) { 
            cout << "Found: " << line << "\n"; 
            found = true; 
            break; }
    }
    f.close();
    if (!found) {
        cout << "Not found.\n";
    }
}

// ########################## Teacher: Quiz Management ##########################
void createQuiz(const string& teacherId) {
    Quiz q;
    cout << "Quiz ID: "; 
    cin >> q.quizId;
    cout << "Title: "; 
    cin >> q.title;
    cout << "Subject: "; 
    cin >> q.subject;
    q.teacherId = teacherId;
    cout << "Description (one word or underscore): "; 
    cin >> q.description;
    cout << "Number of questions (<= " << MAX_QUESTIONS << "): ";
    if (!safeReadInt(q.questionCount) || q.questionCount < 1 || q.questionCount > MAX_QUESTIONS) {
        cout << "Invalid count.\n"; 
        return;
    }
    cout << "Timer per question (seconds, 0 for none): ";
    if (!safeReadInt(q.timerSeconds) || q.timerSeconds < 0) { 
        cout << "Invalid timer.\n"; 
        return; 
    }

    Question questions[MAX_QUESTIONS];
    for (int i = 0; i < q.questionCount; i++) {
        cout << "\nQ" << (i+1) << " text: "; 
        clearInput(); 
        getline(cin, questions[i].text);
        cout << "Option 1: "; 
        getline(cin, questions[i].options[0]);
        cout << "Option 2: "; 
        getline(cin, questions[i].options[1]);
        cout << "Option 3: "; 
        getline(cin, questions[i].options[2]);
        cout << "Option 4: "; 
        getline(cin, questions[i].options[3]);
        cout << "Correct option index (0-3): ";
        if (!safeReadInt(questions[i].correctIndex) || questions[i].correctIndex < 0 || questions[i].correctIndex > 3) {
            cout << "Invalid index.\n"; 
            return;
        }
        clearInput();
    }

    saveQuiz(q, questions, q.questionCount);
    cout << "Quiz saved.\n";
}

void saveQuiz(const Quiz& q, Question questions[], int count) {
    // Save quiz header
    ofstream qf("quizzes.txt", ios::app);
    qf << q.quizId << " " << q.title << " " << q.subject << " " << q.teacherId<< " " << q.description << " " << count << " " << q.timerSeconds << "\n";
    qf.close();

    // Save questions
    string qfile = "quiz_questions_" + q.quizId + ".txt";
    ofstream qs(qfile);
    for (int i = 0; i < count; i++) {
        qs << "Q:" << questions[i].text << "\n";
        qs << "A:" << questions[i].options[0] << "|" << questions[i].options[1] << "|"<< questions[i].options[2] << "|" << questions[i].options[3] << "\n";
        qs << "C:" << questions[i].correctIndex << "\n";
    }
    qs.close();
}

bool loadQuizById(const string& quizId, Quiz& q, Question questions[], int& count) {
    ifstream qf("quizzes.txt");
    bool found = false;
    while (qf >> q.quizId >> q.title >> q.subject >> q.teacherId >> q.description >> q.questionCount >> q.timerSeconds) {
        if (q.quizId == quizId) { 
            found = true; 
            break; 
        }
    }
    qf.close();
    if (!found){
        return false;
    }

    count = 0;
    string qfile = "quiz_questions_" + quizId + ".txt";
    ifstream qs(qfile);
    string line;
    while (getline(qs, line)) {
        if (line.rfind("Q:", 0) == 0) {
            questions[count].text = line.substr(2);
            getline(qs, line); // A:
            if (line.rfind("A:", 0) == 0) {
                string opts = line.substr(2);
                // split by '|'
                string tmp = ""; int oi = 0;
                for (size_t i = 0; i <= opts.size(); i++) {
                    if (i == opts.size() || opts[i] == '|') {
                        if (oi < 4) {
                            questions[count].options[oi++] = tmp;
                        }
                        tmp.clear();
                    } 
                    else {
                        tmp += opts[i];
                    }
                }
            }
            getline(qs, line); // C:
            if (line.rfind("C:", 0) == 0) {
                questions[count].correctIndex = stoi(line.substr(2));
            }
            count++;
        }
    }
    qs.close();
    return true;
}

void editQuiz(const string& teacherId) {
    string quizId;
    cout << "Enter quizId to edit: "; 
    cin >> quizId;

    Quiz q; Question questions[MAX_QUESTIONS]; 
    int count = 0;
    if (!loadQuizById(quizId, q, questions, count)) {
        cout << "Quiz not found.\n"; 
        return;
    }
    if (q.teacherId != teacherId) { 
        cout << "You can only edit your own quizzes.\n"; 
        return; 
    }

    cout << "Editing quiz: " << q.title << " (" << count << " questions)\n";
    cout << "1. Change title\n2. Change description\n3. Change timer\n4. Edit a question\n5. Add question\n6. Delete question\nChoice: ";
    int c; if (!safeReadInt(c)) { 
        cout << "Enter a number.\n"; 
        return; 
    }
    clearInput();

    if (c == 1) { 
        cout << "New title: "; 
        cin >> q.title; 
    }
    else if (c == 2) { 
        cout << "New description: "; 
        cin >> q.description; 
    }
    else if (c == 3) { 
        cout << "New timer (seconds): "; 
        safeReadInt(q.timerSeconds); 
    }
    else if (c == 4) {
        int qi; 
        cout << "Question index (0-" << count-1 << "): "; 
        if (!safeReadInt(qi) || qi < 0 || qi >= count) { 
            cout << "Invalid.\n"; 
            return; 
        }
        cout << "New text: "; 
        clearInput();
        getline(cin, questions[qi].text);
        cout << "Option1: "; 
        clearInput();
        getline(cin, questions[qi].options[0]);
        cout << "Option2: "; 
        clearInput();
        getline(cin, questions[qi].options[1]);
        cout << "Option3: "; 
        clearInput();
        getline(cin, questions[qi].options[2]);
        cout << "Option4: "; 
        clearInput();
        getline(cin, questions[qi].options[3]);
        cout << "Correct index (0-3): "; 
        clearInput();
        safeReadInt(questions[qi].correctIndex);
    }
    else if (c == 5) {
        if (count >= MAX_QUESTIONS) { 
            cout << "Max questions reached.\n"; 
        }
        else {
            cout << "New question text: "; 
            clearInput();
            getline(cin, questions[count].text);
            cout << "Option1: "; 
            clearInput();
            getline(cin, questions[count].options[0]);
            cout << "Option2: "; 
            clearInput();
            getline(cin, questions[count].options[1]);
            cout << "Option3: "; 
            clearInput();
            getline(cin, questions[count].options[2]);
            cout << "Option4: "; 
            clearInput();
            getline(cin, questions[count].options[3]);
            cout << "Correct index (0-3): "; 
            clearInput();
            safeReadInt(questions[count].correctIndex);
            count++;
        }
    }
    else if (c == 6) {
        int qi; 
        cout << "Delete index (0-" << count-1 << "): "; 
        if (!safeReadInt(qi) || qi < 0 || qi >= count) { 
            cout << "Invalid.\n"; 
            return; 
        }
        for (int i = qi; i < count-1; i++){
            questions[i] = questions[i+1];
        }
        count--;
    } 
    else { 
        cout << "Invalid choice.\n"; 
        return; 
    }

    q.questionCount = count;
    // Rewrite quiz header file: load all, rewrite with updated line
    string lines[MAX_QUIZZES]; 
    int n = 0;
    {
        ifstream qf("quizzes.txt"); 
        string line;
        while (getline(qf, line)) {
            lines[n++] = line;
        }
        qf.close();
    }
    {
        ofstream out("quizzes.txt");
        for (int i = 0; i < n; i++) {
            // line starts with quizId
            if (lines[i].rfind(q.quizId + " ", 0) == 0) {
                out << q.quizId << " " << q.title << " " << q.subject << " " << q.teacherId<< " " << q.description << " " << q.questionCount << " " << q.timerSeconds << "\n";
            } 
            else {
                out << lines[i] << "\n";
            }
        }
        out.close();
    }
    // Rewrite questions file
    saveQuiz(q, questions, count);
    cout << "Quiz updated.\n";
}

void assignQuizToClass(const string& teacherId) {
    string quizId; char section;
    cout << "Quiz ID: "; 
    cin >> quizId;
    cout << "Class Section (char): "; 
    cin >> section;

    // verify quiz belongs to teacher
    Quiz q; 
    Question qs[MAX_QUESTIONS]; 
    int cnt;
    if (!loadQuizById(quizId, q, qs, cnt)) { 
        cout << "Quiz not found.\n"; 
        return;
    }
    if (q.teacherId != teacherId) {
        cout << "You can only assign your own quizzes.\n"; 
        return;
    }

    ofstream a("assignments.txt", ios::app);
    a << quizId << " " << section << " " << teacherId << "\n";
    a.close();
    cout << "Assigned quiz " << quizId << " to section " << section << ".\n";
}

void viewClassResults(const string& teacherId) {
    char section; cout << "Section: "; 
    cin >> section;
    ifstream a("assignments.txt"); 
    string qid, tid; char sec; 
    bool any = false;
    while (a >> qid >> sec >> tid) {
        if (tid == teacherId && sec == section) {
            // show all results for this quiz
            ifstream r("results.txt"); 
            Result res; 
            string line;
            while (r >> res.regNo >> res.quizId >> res.score >> res.total >> res.timestamp) {
                if (res.quizId == qid) {
                    cout << "Quiz " << qid << " | " << res.regNo << " : " << res.score << "/" << res.total << " at " << res.timestamp << "\n";
                    any = true;
                }
            }
            r.close();
        }
    }
    a.close();
    if (!any){
        cout << "No results found for section.\n";
    }
}

void viewStudentResultsByTeacher(const string& teacherId) {
    string reg; cout << "Student Reg No: "; cin >> reg;
    ifstream r("results.txt"); Result res; 
    bool any = false;
    while (r >> res.regNo >> res.quizId >> res.score >> res.total >> res.timestamp) {
        // verify quiz belongs to teacher
        Quiz q; Question qs[MAX_QUESTIONS]; int cnt;
        if (loadQuizById(res.quizId, q, qs, cnt) && q.teacherId == teacherId && res.regNo == reg) {
            cout << "Quiz " << res.quizId << ": " << res.score << "/" << res.total << " at " << res.timestamp << "\n";
            any = true;
        }
    }
    r.close();
    if (!any){ 
        cout << "No results for this student.\n";
    }
}

// ########################## Student: Assigned + Take Quiz ##########################
void viewAssignedQuizzes(const char section) {
    ifstream a("assignments.txt"); 
    string qid, tid; char sec; 
    bool any = false;
    while (a >> qid >> sec >> tid) {
        if (sec == section) {
            Quiz q; Question qs[MAX_QUESTIONS]; int cnt;
            if (loadQuizById(qid, q, qs, cnt)) {
                cout << "Quiz " << q.quizId << " | " << q.title << " | Subject: " << q.subject << " | Questions: " << q.questionCount << "\n";
                any = true;
            }
        }
    }
    a.close();
    if (!any) 
        cout << "No quizzes assigned to your section.\n";
}

void takeQuiz(const string& regNo) {
    string quizId; 
    cout << "Enter quizId to take: "; 
    cin >> quizId;
    Quiz q; Question qs[MAX_QUESTIONS]; 
    int count = 0;
    if (!loadQuizById(quizId, q, qs, count)) { 
        cout << "Quiz not found.\n"; 
        return; 
    }

    // Randomize questions order (simple shuffle using array indices)
    int order[MAX_QUESTIONS];
    for (int i = 0; i < count; i++) order[i] = i;
    srand((unsigned)time(nullptr));
    for (int i = 0; i < count; i++) {
        int j = randint(0, count-1);
        int tmp = order[i]; 
        order[i] = order[j]; 
        order[j] = tmp;
    }

    int score = 0;
    cout << "\nStarting quiz: " << q.title << " (" << count << " questions)\nInstructions:\n   Answer Precisely and wisely.";
    for (int k = 0; k < count; k++) {
        int i = order[k];
        int optOrder[4] = {0,1,2,3};
        for (int x = 0; x < 4; x++){
            int y = randint(0,3);
            int t = optOrder[x]; 
            optOrder[x] = optOrder[y];
            optOrder[y] = t;
        }
        int correctDisplayedIndex = -1;
        for (int x = 0; x < 4; x++){
            if (optOrder[x] == qs[i].correctIndex){ 
                correctDisplayedIndex = x;
            }
        }

        cout << "\nQ" << (k+1) << ": " << qs[i].text << "\n";
        for (int x = 0; x < 4; x++) {
            cout << x << ") " << qs[i].options[optOrder[x]] << "\n";
        }
        i++;
        int ans;
        bool answered;
        if (q.timerSeconds > 0) {
            cout << "Answer within " << q.timerSeconds << " seconds (0-3): ";
            int elapsed = 0;
            while (elapsed < q.timerSeconds){
                if (_kbhit()){
                    char ch = _getch();
                    if (ch >= '0' && ch <= '3'){
                        ans = ch ;
                        cout << ans << endl;
                        answered = true;
                        break;
                    }
                    else {
                        cout<<"Invalid. Counting as wrong.\n";
                        answered = true;
                        ans = -1;
                        break;
                    }
                }
                Sleep(1000); // wait 1 second
                elapsed++;
            }
            if (!answered) {
                cout << "\nTime's up! Moving to next question.\n";
                ans = -1;
                }
        } 
        else {
                cout << "Your answer (0-3): ";
                 if (!safeReadInt(ans) || ans < 0 || ans > 3) { 
                    cout << "Invalid. Counting as wrong.\n"; 
                    ans = -1; 
                }
            }
        if (ans == correctDisplayedIndex) {
            score++;
             cout << "Correct!\n";
            } 
        else {
            cout << "Wrong. Correct was: " << correctDisplayedIndex << "\n";
        }
        }

    cout << "\nQuiz finished. Score: " << score << "/" << count << "\n";
    submitQuizResult(regNo, quizId, score, count);
}

void submitQuizResult(const string& regNo, const string& quizId, int score, int total) {
    ofstream r("results.txt", ios::app);
    r << regNo << " " << quizId << " " << score << " " << total << " " << nowTimestamp() << "\n";
    r.close();
    cout << "Result saved.\n";
}

void viewStudentGrades(const string& regNo) {
    ifstream r("results.txt"); 
    Result res; 
    bool any = false;
    while (r >> res.regNo >> res.quizId >> res.score >> res.total >> res.timestamp) {
        if (res.regNo == regNo) {
            // Simple grading: A >= 80%, B >= 60%, C >= 40%, D >= 20%, F otherwise
            int pct = (res.total > 0) ? (res.score * 100 / res.total) : 0;
            char grade = 'F';
            if (pct >= 80){
                grade = 'A';
            }
            else if (pct >= 60) {
                grade = 'B';
            }
            else if (pct >= 40) {
                grade = 'C';
            }
            else if (pct >= 20) {
                grade = 'D';
            }
            cout << "Quiz " << res.quizId << ": " << res.score << "/" << res.total<< " (" << pct << "%) Grade: " << grade << " at " << res.timestamp << "\n";
            any = true;
        }
    }
    r.close();
    if (!any){
        cout << "No grades found.\n";
    }
}

// ########################## Logout ##########################
void logout() {
    cout << "\nLogging out...\n";
    login();
}

// ##########################  MAIN ########################## 
int main() {
    // Ensure srand seeded
    srand((unsigned)time(nullptr));
    login();
    return 0;
}