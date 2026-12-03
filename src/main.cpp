#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;


struct Feedback {
    string id;
    string timestamp;
    string storeId;
    string productId;   
    int score;
    string comment;
};

struct Product {
    string id;
    string name;
    string category;
    string brand;
    string price;       
    string rating;
};


void splitCsv(const string& line, vector<string>& cols) {
    cols.clear();
    size_t start = 0;
    size_t pos = line.find(',', start);
    while (pos != string::npos) {
        cols.push_back(line.substr(start, pos - start));
        start = pos + 1;
        pos = line.find(',', start);
    }
    cols.push_back(line.substr(start));
}


bool parseScore(const string& text, int& score) {
    if (text.empty() || text.size() > 2) return false;
    int value = 0;
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] < '0' || text[i] > '9') return false;
        value = value * 10 + (text[i] - '0');
    }
    if (value < 0 || value > 10) return false;
    score = value;
    return true;
}


bool productExists(const vector<Product>& products, const string& id) {
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].id == id) return true;
    }
    return false;
}

bool loadProducts(const string& path, vector<Product>& products) {
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Error: cannot open " << path << endl;
        return false;
    }
    string line;
    getline(file, line);                 
    int lineNo = 1;
    vector<string> cols;
    while (getline(file, line)) {
        lineNo++;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        splitCsv(line, cols);
        if (cols.size() != 6) {
            cerr << "Warning " << path << " line " << lineNo
                 << ": wrong column count -> skipped" << endl;
            continue;
        }
        Product p = {cols[0], cols[1], cols[2], cols[3], cols[4], cols[5]};
        products.push_back(p);
    }
    file.close();
    return true;
}

bool loadFeedback(const string& path, const vector<Product>& products,
                  vector<Feedback>& feedbacks) {
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Error: cannot open " << path << endl;
        return false;
    }
    string line;
    getline(file, line);                
    int lineNo = 1;
    vector<string> cols;
    while (getline(file, line)) {
        lineNo++;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        splitCsv(line, cols);
        if (cols.size() != 6) {
            cerr << "Warning " << path << " line " << lineNo
                 << ": wrong column count -> skipped" << endl;
            continue;
        }
        int score;
        if (!parseScore(cols[4], score)) {
            cerr << "Warning " << path << " line " << lineNo
                 << ": invalid score '" << cols[4] << "' -> skipped" << endl;
            continue;
        }
        if (cols[3] != "-" && !productExists(products, cols[3])) {
            cerr << "Warning " << path << " line " << lineNo
                 << ": unknown product " << cols[3] << " -> skipped" << endl;
            continue;
        }
        Feedback f = {cols[0], cols[1], cols[2], cols[3], score, cols[5]};
        feedbacks.push_back(f);
    }
    file.close();
    return true;
}
void sortProductsById(vector<Product>& products) {
    int n = static_cast<int>(products.size());
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (products[j].id < products[minIndex].id) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            Product temp = products[i];
            products[i] = products[minIndex];
            products[minIndex] = temp;
        }
    }
}


string npsGroup(int score) {
    if (score >= 9) return "Promoter";
    if (score >= 7) return "Passive";
    return "Detractor";
}

void computeNps(const vector<Feedback>& feedbacks, int& promoters, int& passives,
                int& detractors, double& nps) {
    promoters = 0;
    passives = 0;
    detractors = 0;
    for (size_t i = 0; i < feedbacks.size(); i++) {
        string group = npsGroup(feedbacks[i].score);
        if (group == "Promoter") promoters++;
        else if (group == "Passive") passives++;
        else detractors++;
    }
    int total = promoters + passives + detractors;
    if (total == 0) {
        nps = 0.0;
        return;
    }
    nps = 100.0 * promoters / total - 100.0 * detractors / total;
}

int binarySearchById(const vector<Product>& products, const string& targetId,
                     int left, int right) {
    if (left > right) {
        return -1;
    }
    int mid = left + (right - left) / 2;
    if (products[mid].id == targetId) {
        return mid;
    }
    if (targetId < products[mid].id) {
        return binarySearchById(products, targetId, left, mid - 1);
    }
    return binarySearchById(products, targetId, mid + 1, right);
}

int findProduct(const vector<Product>& products, const string& targetId) {
    if (products.empty()) {
        return -1;
    }
    return binarySearchById(products, targetId, 0,
                            static_cast<int>(products.size()) - 1);
}
#include <cctype> 

string toLower(const string& s) {
    string result = s;

    for (char& c : result) {
        c = static_cast<char>(
            tolower(static_cast<unsigned char>(c))
        );
    }

    return result;
}

bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z');
}

bool containsWord(const string& text, const string& keyword) {
    string t = toLower(text);
    string k = toLower(keyword);

    if (k.empty()) return false;

    size_t pos = t.find(k);

    while (pos != string::npos) {
        bool leftOk = (pos == 0) || !isLetter(t[pos - 1]);

        size_t end = pos + k.size();

        bool rightOk = (end >= t.size()) || !isLetter(t[end]);

        if (leftOk && rightOk) return true;

        pos = t.find(k, pos + 1);
    }

    return false;
}

bool validFeedback(const vector<Product>& products, const string& timestamp,
                   const string& productId, const string& scoreText,
                   const string& comment, string& reason, int& score) {
    if (timestamp.empty() || timestamp.find(',') != string::npos) {
        reason = "invalid timestamp";
        return false;
    }
    if (productId != "-" && findProduct(products, productId) == -1) {
        reason = "unknown product " + productId;
        return false;
    }
    if (!parseScore(scoreText, score)) {
        reason = "score must be a number from 0 to 10";
        return false;
    }
    if (comment.find(',') != string::npos) {
        reason = "comment must not contain a comma";
        return false;
    }
    return true;
}

string nextFeedbackId(const string& path) {
    int maxNumber = 0;
    ifstream file(path);
    string line;
    getline(file, line);
    while (getline(file, line)) {
        size_t comma = line.find(',');
        if (comma == string::npos) continue;
        int number = 0;
        for (size_t j = 1; j < comma; j++) {
            if (line[j] >= '0' && line[j] <= '9') number = number * 10 + (line[j] - '0');
        }
        if (number > maxNumber) maxNumber = number;
    }
    file.close();
    string digits = to_string(maxNumber + 1);
    while (digits.size() < 3) digits = "0" + digits;
    return "F" + digits;
}

bool addFeedback(const string& path, const string& storeId, const string& timestamp,
                 const string& productId, int score, const string& comment,
                 vector<Feedback>& feedbacks) {
    string id = nextFeedbackId(path);
    ofstream file(path, ios::app);
    if (!file.is_open()) {
        cerr << "Error: cannot open " << path << " for writing" << endl;
        return false;
    }
    file << id << "," << timestamp << "," << storeId << "," << productId << ","
         << score << "," << comment << "\n";
    file.close();
    Feedback f = {id, timestamp, storeId, productId, score, comment};
    feedbacks.push_back(f);
    return true;
}

void askAndAddFeedback(const string& path, const string& storeId,
                       const vector<Product>& products, vector<Feedback>& feedbacks) {
    string timestamp, productId, scoreText, comment, reason;
    int score = 0;
    cout << "Timestamp (YYYY-MM-DD HH:MM): ";
    getline(cin, timestamp);
    cout << "Product id (or - for general feedback): ";
    getline(cin, productId);
    cout << "Score (0-10): ";
    getline(cin, scoreText);
    cout << "Comment: ";
    getline(cin, comment);
    if (!validFeedback(products, timestamp, productId, scoreText, comment, reason, score)) {
        cerr << "Rejected: " << reason << endl;
        return;
    }
    if (addFeedback(path, storeId, timestamp, productId, score, comment, feedbacks)) {
        cout << "Added feedback to " << path << endl;
    }
}

int main(int argc, char* argv[]) {
    string folder = (argc > 1) ? argv[1] : "data/sample";
    string storeId = "S001";
    bool addMode = false;
    for (int i = 2; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--add") addMode = true;
        else storeId = arg;
    }
    vector<Product> products;
    vector<Feedback> feedbacks;
    if (!loadProducts(folder + "/products.csv", products)) return 1;
    sortProductsById(products);
    if (!loadFeedback(folder + "/feedback.csv", products, feedbacks)) return 1;
    if (addMode) {
        askAndAddFeedback(folder + "/feedback.csv", storeId, products, feedbacks);
    }
    cout << "Loaded " << products.size() << " products, "
         << feedbacks.size() << " feedback" << endl;
    int p, pa, d;
    double nps;
    computeNps(feedbacks, p, pa, d, nps);
    cout << "Promoter: " << p << ", Passive: " << pa << ", Detractor: " << d << endl;
    cout << fixed << setprecision(1) << "NPS: " << nps << endl;
    return 0;
}
