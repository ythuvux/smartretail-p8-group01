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

// ===== TEMPORARY stand-ins for T06 / T08 (delete when their PRs are merged) =====
struct Topic {
    string name;
    vector<string> keywords;
};

vector<Topic> topics = {
    {"STOCKOUT", {"het hang", "khong con size"}},
    {"WAITING", {"doi lau", "xep hang"}},
    {"STAFF", {"nhan vien", "tu van"}},
    {"PRICE", {"khuyen mai", "gia tot"}},
    {"STORE_ENV", {"chat", "sach se", "ban"}},
    {"CHECKOUT", {"thanh toan", "tinh tien"}}
};

vector<string> tagTopics(const string& comment) {
    vector<string> result;
    for (size_t i = 0; i < topics.size(); i++) {
        for (size_t j = 0; j < topics[i].keywords.size(); j++) {
            if (containsWord(comment, topics[i].keywords[j])) {
                result.push_back(topics[i].name);
                break;
            }
        }
    }
    return result;
}

vector<int> rankTopics(const vector<int>& counts) {
    vector<int> order;
    for (size_t i = 0; i < counts.size(); i++) order.push_back(static_cast<int>(i));
    for (size_t pass = 0; pass + 1 < order.size(); pass++) {
        for (size_t j = 0; j + 1 < order.size() - pass; j++) {
            if (counts[order[j]] < counts[order[j + 1]]) {
                int temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }
    return order;
}
// ===== end of temporary block =====

// ===== T10: printReport =====
char groupSymbol(const string& group) {
    if (group == "Promoter") return '+';
    if (group == "Passive") return '~';
    return '-';
}

double percentOf(int part, int total) {
    if (total == 0) return 0.0;
    return 100.0 * part / total;
}

int topicIndex(const string& name) {
    for (size_t i = 0; i < topics.size(); i++) {
        if (topics[i].name == name) return static_cast<int>(i);
    }
    return -1;
}

// Selection sort for a small vector of strings (no std::sort).
void sortStrings(vector<string>& v) {
    for (size_t i = 0; i + 1 < v.size(); i++) {
        size_t minIndex = i;
        for (size_t j = i + 1; j < v.size(); j++) {
            if (v[j] < v[minIndex]) minIndex = j;
        }
        if (minIndex != i) {
            string temp = v[i];
            v[i] = v[minIndex];
            v[minIndex] = temp;
        }
    }
}

void printGroupLine(const string& label, const vector<string>& ids, int total) {
    cout << left << setw(21) << label << right << setw(4) << ids.size()
         << "   " << fixed << setprecision(2) << setw(6)
         << percentOf(static_cast<int>(ids.size()), total) << "%  ";
    for (size_t i = 0; i < ids.size(); i++) cout << " " << ids[i];
    cout << endl;
}

// "P003 x2", "P001" ... from a list of product ids (sorted first).
string joinProducts(vector<string> products) {
    if (products.empty()) return "-";
    sortStrings(products);
    string result;
    size_t i = 0;
    while (i < products.size()) {
        size_t j = i;
        while (j < products.size() && products[j] == products[i]) j++;
        size_t times = j - i;
        if (!result.empty()) result += " ";
        result += products[i];
        if (times > 1) result += " x" + to_string(times);
        i = j;
    }
    return result;
}

void printReport(const string& storeId, const vector<Feedback>& feedbacks) {
    // 1. Keep only the chosen store.
    vector<Feedback> list;
    for (size_t i = 0; i < feedbacks.size(); i++) {
        if (feedbacks[i].storeId == storeId) list.push_back(feedbacks[i]);
    }
    int total = static_cast<int>(list.size());

    // 2. Groups: ids of each group.
    vector<string> promoterIds, passiveIds, detractorIds;
    for (size_t i = 0; i < list.size(); i++) {
        string group = npsGroup(list[i].score);
        if (group == "Promoter") promoterIds.push_back(list[i].id);
        else if (group == "Passive") passiveIds.push_back(list[i].id);
        else detractorIds.push_back(list[i].id);
    }
    double pPro = percentOf(static_cast<int>(promoterIds.size()), total);
    double pDet = percentOf(static_cast<int>(detractorIds.size()), total);
    double nps = pPro - pDet;
    if (nps > -0.05 && nps < 0.05) nps = 0.0;   // avoid printing -0.0

    cout << "EXPERIENCE REPORT - " << storeId << "          ("
         << total << " feedback)" << endl;
    cout << "--------------------------------" << endl;
    printGroupLine("Promoters      (9-10):", promoterIds, total);
    printGroupLine("Passives       (7-8) :", passiveIds, total);
    printGroupLine("Detractors     (0-6) :", detractorIds, total);
    cout << fixed << setprecision(2) << "NPS = " << pPro << "% - " << pDet
         << "% = " << setprecision(1) << nps << endl;

    // 3. Topics: counts, ids with group symbol, pain points.
    size_t n = topics.size();
    vector<int> counts(n, 0);
    vector<int> painCounts(n, 0);
    vector<vector<string> > topicIds(n);
    vector<vector<string> > painProducts(n);
    for (size_t i = 0; i < list.size(); i++) {
        string group = npsGroup(list[i].score);
        vector<string> tags = tagTopics(list[i].comment);
        for (size_t t = 0; t < tags.size(); t++) {
            int idx = topicIndex(tags[t]);
            if (idx < 0) continue;
            counts[idx]++;
            topicIds[idx].push_back(list[i].id + "(" + groupSymbol(group) + ")");
            if (group == "Detractor") {
                painCounts[idx]++;
                if (list[i].productId != "-") painProducts[idx].push_back(list[i].productId);
            }
        }
    }

    cout << "TOPIC BREAKDOWN          (+ promoter, ~ passive, - detractor)" << endl;
    vector<int> order = rankTopics(counts);
    for (size_t k = 0; k < order.size(); k++) {
        int idx = order[k];
        if (counts[idx] == 0) continue;
        cout << left << setw(16) << topics[idx].name << right << setw(2) << counts[idx] << "    ";
        for (size_t j = 0; j < topicIds[idx].size(); j++) {
            if (j > 0) cout << " ";
            cout << topicIds[idx][j];
        }
        cout << endl;
    }

    cout << "TOP PAIN POINTS          (detractors only)" << endl;
    vector<int> painOrder = rankTopics(painCounts);
    int rank = 0;
    for (size_t k = 0; k < painOrder.size(); k++) {
        int idx = painOrder[k];
        if (painCounts[idx] == 0) continue;
        rank++;
        cout << rank << ". " << left << setw(16) << topics[idx].name << right
             << setw(2) << painCounts[idx] << "      products: "
             << joinProducts(painProducts[idx]) << endl;
    }
}
int main(int argc, char* argv[]) {
    string folder = (argc > 1) ? argv[1] : "data/sample";
    vector<Product> products;
    vector<Feedback> feedbacks;
    if (!loadProducts(folder + "/products.csv", products)) return 1;
    sortProductsById(products);
    if (!loadFeedback(folder + "/feedback.csv", products, feedbacks)) return 1;
    cout << "Loaded " << products.size() << " products, "
         << feedbacks.size() << " feedback" << endl;
    string storeId = "S001";
    if (argc > 2 && string(argv[2]) != "--add") storeId = argv[2];
    printReport(storeId, feedbacks);
    return 0;
}
