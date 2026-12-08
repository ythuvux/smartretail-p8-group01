#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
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

bool validFeedback(const vector<Product>& products, const string& productId,
                   const string& scoreText, const string& comment,
                   string& reason, int& score) {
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

string currentTimestamp() {
    time_t now = time(0);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", localtime(&now));
    return string(buffer);
}

bool endsWithNewline(const string& path) {
    ifstream file(path);
    char last = '\n';
    char c;
    while (file.get(c)) last = c;
    return last == '\n';
}

bool addFeedback(const string& path, const string& storeId, const string& productId,
                 int score, const string& comment, vector<Feedback>& feedbacks) {
    string id = nextFeedbackId(path);
    string timestamp = currentTimestamp();
    string text = toLower(comment);
    bool needNewline = !endsWithNewline(path);
    ofstream file(path, ios::app);
    if (!file.is_open()) {
        cerr << "Error: cannot open " << path << " for writing" << endl;
        return false;
    }
    if (needNewline) file << "\n";
    file << id << "," << timestamp << "," << storeId << "," << productId << ","
         << score << "," << text << "\n";
    file.close();
    Feedback f = {id, timestamp, storeId, productId, score, text};
    feedbacks.push_back(f);
    return true;
}

void askAndAddFeedback(const string& path, const string& storeId,
                       const vector<Product>& products, vector<Feedback>& feedbacks) {
    string productId, scoreText, comment, reason;
    int score = 0;
    cout << "Product id (or - for general feedback): ";
    getline(cin, productId);
    cout << "Score (0-10): ";
    getline(cin, scoreText);
    cout << "Comment: ";
    getline(cin, comment);
    if (!validFeedback(products, productId, scoreText, comment, reason, score)) {
        cerr << "Rejected: " << reason << endl;
        return;
    }
    if (addFeedback(path, storeId, productId, score, comment, feedbacks)) {
        cout << "Added feedback to " << path << endl;
    }
}

struct Topic {
    string name;
    vector<string> keywords;
};

vector<Topic> makeTopics() {
    vector<Topic> topics = {
        {"STOCKOUT", {"het hang", "khong con size"}},
        {"WAITING", {"doi lau", "xep hang"}},
        {"STAFF", {"nhan vien", "tu van"}},
        {"PRICE", {"khuyen mai", "gia tot"}},
        {"STORE_ENV", {"chat", "sach se", "ban"}},
        {"CHECKOUT", {"thanh toan", "tinh tien"}}
    };
    return topics;
}

vector<string> tagTopics(const string& comment, const vector<Topic>& topics) {
    vector<string> tags;
    for (size_t i = 0; i < topics.size(); i++) {
        bool matched = false;
        for (size_t j = 0; j < topics[i].keywords.size() && !matched; j++) {
            if (containsWord(comment, topics[i].keywords[j])) {
                matched = true;
            }
        }
        if (matched) {
            tags.push_back(topics[i].name);
        }
    }
    return tags;
}
struct TopicEntry {
    string feedbackId;
    char symbol;
};

struct ProductCount {
    string productId;
    int count;
};

struct TopicStat {
    string name;
    vector<TopicEntry> entries;
    int detractorCount;
    vector<ProductCount> products;
};

char groupSymbol(int score) {
    string group = npsGroup(score);
    if (group == "Promoter") return '+';
    if (group == "Passive") return '~';
    return '-';
}

void addProduct(vector<ProductCount>& products, const string& productId) {
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].productId == productId) {
            products[i].count++;
            return;
        }
    }
    ProductCount pc = {productId, 1};
    products.push_back(pc);
}

void sortProductCounts(vector<ProductCount>& list) {
    int n = static_cast<int>(list.size());
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (list[j].productId > list[j + 1].productId) {
                ProductCount temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

int rankValue(const TopicStat& stat, bool detractorsOnly) {
    if (detractorsOnly) return stat.detractorCount;
    return static_cast<int>(stat.entries.size());
}

void bubbleSortTopics(vector<TopicStat>& list, bool detractorsOnly) {
    int n = static_cast<int>(list.size());
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (rankValue(list[j], detractorsOnly) < rankValue(list[j + 1], detractorsOnly)) {
                TopicStat temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

void rankTopics(const vector<Feedback>& feedbacks, const vector<Topic>& topics,
                vector<TopicStat>& topicTable, vector<TopicStat>& painPoints) {
    vector<TopicStat> stats;
    for (size_t t = 0; t < topics.size(); t++) {
        TopicStat stat;
        stat.name = topics[t].name;
        stat.detractorCount = 0;
        stats.push_back(stat);
    }
    for (size_t i = 0; i < feedbacks.size(); i++) {
        vector<string> tags = tagTopics(feedbacks[i].comment, topics);
        char symbol = groupSymbol(feedbacks[i].score);
        for (size_t k = 0; k < tags.size(); k++) {
            for (size_t t = 0; t < stats.size(); t++) {
                if (stats[t].name == tags[k]) {
                    TopicEntry entry = {feedbacks[i].id, symbol};
                    stats[t].entries.push_back(entry);
                    if (symbol == '-') {
                        stats[t].detractorCount++;
                        if (feedbacks[i].productId != "-") {
                            addProduct(stats[t].products, feedbacks[i].productId);
                        }
                    }
                }
            }
        }
    }
    topicTable.clear();
    painPoints.clear();
    for (size_t t = 0; t < stats.size(); t++) {
        sortProductCounts(stats[t].products);
        if (!stats[t].entries.empty()) topicTable.push_back(stats[t]);
        if (stats[t].detractorCount > 0) painPoints.push_back(stats[t]);
    }
    bubbleSortTopics(topicTable, false);
    bubbleSortTopics(painPoints, true);
}




double percentOf(int part, int total) {
    if (total == 0) return 0.0;
    return 100.0 * part / total;
}

void printGroupLine(const string& label, const vector<string>& ids, int total) {
    cout << left << setw(21) << label << right << setw(4) << ids.size()
         << "   " << fixed << setprecision(2) << setw(6)
         << percentOf(static_cast<int>(ids.size()), total) << "%  ";
    for (size_t i = 0; i < ids.size(); i++) cout << " " << ids[i];
    cout << endl;
}


string joinProducts(const vector<ProductCount>& products) {
    if (products.empty()) return "-";
    string result;
    for (size_t i = 0; i < products.size(); i++) {
        if (i > 0) result += " ";
        result += products[i].productId;
        if (products[i].count > 1) result += " x" + to_string(products[i].count);
    }
    return result;
}

void printReport(const string& storeId, const vector<Feedback>& feedbacks) {
    
    vector<Feedback> list;
    for (size_t i = 0; i < feedbacks.size(); i++) {
        if (feedbacks[i].storeId == storeId) list.push_back(feedbacks[i]);
    }
    int total = static_cast<int>(list.size());

    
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
    if (nps > -0.05 && nps < 0.05) nps = 0.0;   

    cout << "EXPERIENCE REPORT - " << storeId << "          ("
         << total << " feedback)" << endl;
    cout << "--------------------------------" << endl;
    printGroupLine("Promoters      (9-10):", promoterIds, total);
    printGroupLine("Passives       (7-8) :", passiveIds, total);
    printGroupLine("Detractors     (0-6) :", detractorIds, total);
    cout << fixed << setprecision(2) << "NPS = " << pPro << "% - " << pDet
         << "% = " << setprecision(1) << nps << endl;

    
    vector<Topic> topics = makeTopics();
    vector<TopicStat> topicTable, painPoints;
    rankTopics(list, topics, topicTable, painPoints);

    cout << "TOPIC BREAKDOWN          (+ promoter, ~ passive, - detractor)" << endl;
    for (size_t k = 0; k < topicTable.size(); k++) {
        const TopicStat& stat = topicTable[k];
        cout << left << setw(16) << stat.name << right << setw(2) << stat.entries.size() << "    ";
        for (size_t j = 0; j < stat.entries.size(); j++) {
            if (j > 0) cout << " ";
            cout << stat.entries[j].feedbackId << "(" << stat.entries[j].symbol << ")";
        }
        cout << endl;
    }

    cout << "TOP PAIN POINTS          (detractors only)" << endl;
    for (size_t k = 0; k < painPoints.size(); k++) {
        const TopicStat& stat = painPoints[k];
        cout << (k + 1) << ". " << left << setw(16) << stat.name << right
             << setw(2) << stat.detractorCount << "      products: "
             << joinProducts(stat.products) << endl;
    }
}
struct InventoryItem {
    string storeId;
    string productId;
    int stock;
};

struct StockCheck {
    string productId;
    string name;
    bool found;
    int stock;
    bool match;
};

bool parseStock(const string& text, int& stock) {
    if (text.empty() || text.size() > 6) return false;
    int value = 0;
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] < '0' || text[i] > '9') return false;
        value = value * 10 + (text[i] - '0');
    }
    stock = value;
    return true;
}

bool loadInventory(const string& path, vector<InventoryItem>& items) {
    ifstream file(path);
    if (!file.is_open()) return false;
    string line;
    getline(file, line);
    int lineNo = 1;
    vector<string> cols;
    while (getline(file, line)) {
        lineNo++;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        splitCsv(line, cols);
        int stock = 0;
        if (cols.size() != 3 || !parseStock(cols[2], stock)) {
            cerr << "Warning " << path << " line " << lineNo
                 << ": invalid inventory line -> skipped" << endl;
            continue;
        }
        InventoryItem item = {cols[0], cols[1], stock};
        items.push_back(item);
    }
    file.close();
    return true;
}

bool findStock(const vector<InventoryItem>& items, const string& storeId,
               const string& productId, int& stock) {
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i].storeId == storeId && items[i].productId == productId) {
            stock = items[i].stock;
            return true;
        }
    }
    return false;
}

vector<StockCheck> crossCheckStock(const vector<TopicStat>& painPoints,
                                   const vector<InventoryItem>& inventory,
                                   const vector<Product>& products,
                                   const string& storeId, bool& stockoutIsTop) {
    vector<StockCheck> checks;
    stockoutIsTop = false;
    for (size_t k = 0; k < painPoints.size(); k++) {
        if (painPoints[k].name != "STOCKOUT") continue;
        stockoutIsTop = (k == 0);
        for (size_t j = 0; j < painPoints[k].products.size(); j++) {
            StockCheck check;
            check.productId = painPoints[k].products[j].productId;
            int index = findProduct(products, check.productId);
            if (index >= 0) check.name = products[index].name;
            check.stock = 0;
            check.found = findStock(inventory, storeId, check.productId, check.stock);
            check.match = check.found && check.stock == 0;
            checks.push_back(check);
        }
    }
    return checks;
}

void printStockCrossCheck(const string& inventoryPath, const string& storeId,
                          const vector<Product>& products,
                          const vector<Feedback>& feedbacks) {
    vector<InventoryItem> inventory;
    if (!loadInventory(inventoryPath, inventory)) return;

    vector<Feedback> list;
    for (size_t i = 0; i < feedbacks.size(); i++) {
        if (feedbacks[i].storeId == storeId) list.push_back(feedbacks[i]);
    }
    vector<Topic> topics = makeTopics();
    vector<TopicStat> topicTable, painPoints;
    rankTopics(list, topics, topicTable, painPoints);

    bool stockoutIsTop = false;
    vector<StockCheck> checks = crossCheckStock(painPoints, inventory, products,
                                                storeId, stockoutIsTop);
    if (checks.empty()) return;

    cout << "STOCK CROSS-CHECK (STOCKOUT, inventory.csv " << storeId << ")" << endl;
    int matches = 0;
    for (size_t i = 0; i < checks.size(); i++) {
        cout << checks[i].productId << " " << checks[i].name << " - ";
        if (checks[i].found) cout << "stock = " << checks[i].stock;
        else cout << "no inventory row";
        if (checks[i].match) {
            cout << " -> MATCH" << endl;
            matches++;
        } else {
            cout << " -> NO MATCH" << endl;
        }
    }
    cout << "=> " << matches << "/" << checks.size()
         << " products reported out of stock have stock = 0";
    if (stockoutIsTop && matches == static_cast<int>(checks.size())) {
        cout << "; the top pain point matches the stock data.";
    } else if (stockoutIsTop) {
        cout << "; the top pain point is only partly confirmed by the stock data.";
    } else {
        cout << ".";
    }
    cout << endl;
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

    printReport(storeId, feedbacks);
       printStockCrossCheck(folder + "/inventory.csv", storeId, products, feedbacks);
    return 0;
}
