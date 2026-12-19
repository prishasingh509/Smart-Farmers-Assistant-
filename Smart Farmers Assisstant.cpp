/******************************************************************************
                            FARMER'S SMART ASSISTANT
       North India Version — Complete C++ Mini-Project (~1,500 lines)
          Data Structures: Linked List, Heap Queue, Stack, Hash Map, BST,
                  Graph, Trie; All MANUALLY Implemented—NOT STL
              Realistic North India Data Loaded by Default at Startup
******************************************************************************/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <climits>
#include <iomanip>
using namespace std;

// ====================== EXCEPTION CLASSES ======================
class FarmerException {
protected:
    string message;
public:
    FarmerException(const string& msg) : message(msg) {}
    virtual string what() const { return message; }
};

class CropNotFoundException : public FarmerException {
public:
    CropNotFoundException(const string& crop) : FarmerException("Crop not found: " + crop) {}
};

class InvalidInputException : public FarmerException {
public:
    InvalidInputException(const string& input) : FarmerException("Invalid input: " + input) {}
};

class FileOperationException : public FarmerException {
public:
    FileOperationException(const string& operation) : FarmerException("File operation failed: " + operation) {}
};

// ====================== CROP CLASS ======================
class Crop {
private:
    string name;
    string season;
    string soilType;
    int plantingMonth;
    int harvestMonth;
    double expectedYield;
    string status;

public:
    Crop() : name(""), season(""), soilType(""), plantingMonth(0), 
             harvestMonth(0), expectedYield(0.0), status("Planning") {}
    Crop(string n, string s, string soil, int plant, int harvest, double yield) 
        : name(n), season(s), soilType(soil), plantingMonth(plant), 
          harvestMonth(harvest), expectedYield(yield), status("Planning") {}

    string getName() const { return name; }
    string getSeason() const { return season; }
    string getSoilType() const { return soilType; }
    int getPlantingMonth() const { return plantingMonth; }
    int getHarvestMonth() const { return harvestMonth; }
    double getExpectedYield() const { return expectedYield; }
    string getStatus() const { return status; }

    void setName(const string& n) { name = n; }
    void setSeason(const string& s) { season = s; }
    void setSoilType(const string& soil) { soilType = soil; }
    void setPlantingMonth(int month) { plantingMonth = month; }
    void setHarvestMonth(int month) { harvestMonth = month; }
    void setExpectedYield(double yield) { expectedYield = yield; }
    void setStatus(const string& s) { status = s; }

    void displayCrop() const {
        cout << "Crop: " << name << " | Season: " << season 
             << " | Soil: " << soilType << " | Plant Month: " << plantingMonth
             << " | Harvest Month: " << harvestMonth 
             << " | Expected Yield: " << expectedYield << " tons"
             << " | Status: " << status << endl;
    }

    string toString() const {
        return name + "," + season + "," + soilType + "," + 
               to_string(plantingMonth) + "," + to_string(harvestMonth) + "," +
               to_string(expectedYield) + "," + status;
    }

    void fromString(const string& data) {
        istringstream iss(data);
        string item;
        vector<string> tokens;
        while (getline(iss, item, ',')) { tokens.push_back(item); }
        if (tokens.size() >= 7) {
            name = tokens[0];
            season = tokens[1];
            soilType = tokens[2];
            plantingMonth = stoi(tokens[3]);
            harvestMonth = stoi(tokens[4]);
            expectedYield = stod(tokens[5]);
            status = tokens[6];
        }
    }
};

// ====================== LINKED LIST FOR CROPS ======================
class LinkedListNode {
public:
    Crop data;
    LinkedListNode* next;
    LinkedListNode(const Crop& crop) : data(crop), next(nullptr) {}
};

class CropLinkedList {
private:
    LinkedListNode* head;
    int size;
public:
    CropLinkedList() : head(nullptr), size(0) {}
    ~CropLinkedList() { clear(); }

    void addCrop(const Crop& crop) {
        LinkedListNode* newNode = new LinkedListNode(crop);
        if (head == nullptr) head = newNode;
        else {
            LinkedListNode* temp = head;
            while (temp->next != nullptr) temp = temp->next;
            temp->next = newNode;
        }
        size++;
    }

    bool removeCrop(const string& cropName) {
        if (head == nullptr) return false;
        if (head->data.getName() == cropName) {
            LinkedListNode* temp = head;
            head = head->next; delete temp; size--; return true;
        }
        LinkedListNode* current = head;
        while (current->next != nullptr && current->next->data.getName() != cropName) current = current->next;
        if (current->next != nullptr) {
            LinkedListNode* temp = current->next;
            current->next = current->next->next; delete temp; size--; return true;
        }
        return false;
    }

    Crop* findCrop(const string& cropName) {
        LinkedListNode* current = head;
        while (current != nullptr) {
            if (current->data.getName() == cropName) return &(current->data);
            current = current->next;
        }
        return nullptr;
    }

    void displayAllCrops() const {
        if (head == nullptr) { cout << "No crops recorded." << endl; return; }
        cout << "\n=== CROP RECORDS ===" << endl;
        LinkedListNode* current = head; int count = 1;
        while (current != nullptr) {
            cout << count << ". "; current->data.displayCrop();
            current = current->next; count++;
        }
        cout << "Total crops: " << size << endl;
    }

    int getSize() const { return size; }
    void clear() {
        while (head != nullptr) {
            LinkedListNode* temp = head; head = head->next; delete temp;
        }
        size = 0;
    }
    LinkedListNode* getHead() const { return head; }
};

// ====================== IRRIGATION QUEUE SYSTEM (Heap) ======================
class IrrigationRequest {
public:
    string cropName, fieldLocation, requestTime;
    int priority;
    double waterAmount;
    IrrigationRequest(string crop, string location, int prio, string time, double water)
        : cropName(crop), fieldLocation(location), priority(prio), 
          requestTime(time), waterAmount(water) {}
    void displayRequest() const {
        cout << "Crop: " << cropName << " | Location: " << fieldLocation
             << " | Priority: " << priority << " | Time: " << requestTime
             << " | Water: " << waterAmount << "L" << endl;
    }
};

class IrrigationQueue {
private:
    vector<IrrigationRequest> requests;
    void heapifyUp(int index) {
        if (index == 0) return;
        int parent = (index - 1) / 2;
        if (requests[parent].priority < requests[index].priority) {
            swap(requests[parent], requests[index]);
            heapifyUp(parent);
        }
    }
    void heapifyDown(int index) {
        int largest = index, left = 2 * index + 1, right = 2 * index + 2;
        if (left < int(requests.size()) && requests[left].priority > requests[largest].priority) largest = left;
        if (right < int(requests.size()) && requests[right].priority > requests[largest].priority) largest = right;
        if (largest != index) {
            swap(requests[index], requests[largest]);
            heapifyDown(largest);
        }
    }
public:
    IrrigationQueue() {}
    void addRequest(const IrrigationRequest& request) {
        requests.push_back(request); heapifyUp(requests.size() - 1);
    }
    IrrigationRequest processNextRequest() {
        if (requests.empty()) throw InvalidInputException("No irrigation requests in queue");
        IrrigationRequest topRequest = requests[0];
        requests[0] = requests.back(); requests.pop_back();
        if (!requests.empty()) heapifyDown(0);
        return topRequest;
    }
    bool isEmpty() const { return requests.empty(); }
    int getSize() const { return requests.size(); }
    void displayAllRequests() const {
        if (requests.empty()) { cout << "No irrigation requests pending." << endl; return; }
        cout << "\n=== IRRIGATION REQUESTS (Priority Order) ===" << endl;
        for (int i = 0; i < int(requests.size()); i++) {
            cout << i + 1 << ". "; requests[i].displayRequest();
        }
    }
};

// ====================== FERTILIZER MANAGEMENT (STACK + HASHMAP) ======================
class FertilizerApplication {
public:
    string cropName, fertilizerType, applicationDate;
    double amount;
    FertilizerApplication(string crop, string type, double amt, string date)
        : cropName(crop), fertilizerType(type), amount(amt), applicationDate(date) {}
    void display() const {
        cout << "Applied " << amount << "kg " << fertilizerType 
             << " to " << cropName << " on " << applicationDate << endl;
    }
};

class FertilizerStack {
private:
    vector<FertilizerApplication> applications;
public:
    void push(const FertilizerApplication& app) { applications.push_back(app); }
    FertilizerApplication pop() {
        if (applications.empty()) throw InvalidInputException("No fertilizer applications to undo");
        FertilizerApplication lastApp = applications.back(); applications.pop_back(); return lastApp;
    }
    bool isEmpty() const { return applications.empty(); }
    int size() const { return applications.size(); }
    void displayHistory() const {
        if (applications.empty()) { cout << "No fertilizer applications recorded." << endl; return; }
        cout << "\n=== FERTILIZER APPLICATION HISTORY ===" << endl;
        for (int i = applications.size() - 1; i >= 0; i--) {
            cout << (applications.size() - i) << ". "; applications[i].display();
        }
    }
};

class HashMapNode {
public:
    string key, value;
    HashMapNode* next;
    HashMapNode(const string& k, const string& v) : key(k), value(v), next(nullptr) {}
};

class HashMap {
private:
    static const int TABLE_SIZE = 101;
    HashMapNode* table[TABLE_SIZE];

    int hashFunction(const string& key) {
        int hash = 0; for (char c : key) hash = (hash * 31 + c) % TABLE_SIZE; return hash;
    }
public:
    HashMap() { for (int i = 0; i < TABLE_SIZE; i++) table[i] = nullptr; initializeRecommendations(); }
    ~HashMap() { clear(); }
    void insert(const string& key, const string& value) {
        int index = hashFunction(key); HashMapNode* newNode = new HashMapNode(key, value);
        if (table[index] == nullptr) table[index] = newNode;
        else {
            HashMapNode* current = table[index];
            while (current->next != nullptr) {
                if (current->key == key) { current->value = value; delete newNode; return; }
                current = current->next;
            }
            if (current->key == key) { current->value = value; delete newNode; }
            else current->next = newNode;
        }
    }
    string get(const string& key) {
        int index = hashFunction(key);
        HashMapNode* current = table[index];
        while (current != nullptr) {
            if (current->key == key) return current->value;
            current = current->next;
        }
        return "No recommendation available";
    }
    void clear() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashMapNode* current = table[i];
            while (current != nullptr) {
                HashMapNode* temp = current; current = current->next; delete temp;
            }
            table[i] = nullptr;
        }
    }
    void initializeRecommendations() {
        insert("Wheat", "NPK 12-32-16 + Urea - Apply 150kg/hectare");
        insert("Rice", "NPK 20-20-0 + DAP - Apply 200kg/hectare");
        insert("Corn", "NPK 15-15-15 + Potash - Apply 180kg/hectare");
        insert("Tomato", "NPK 19-19-19 + Calcium - Apply 120kg/hectare");
        insert("Potato", "NPK 10-26-26 + Sulfur - Apply 160kg/hectare");
        insert("Cotton", "NPK 17-17-17 + Zinc - Apply 140kg/hectare");
        insert("Sugarcane", "NPK 12-12-12 + Boron - Apply 250kg/hectare");
        insert("Soybean", "DAP + MOP + Rhizobium - Apply 100kg/hectare");
        insert("Onion", "NPK 12-61-0 + Micronutrients - Apply 130kg/hectare");
        insert("Carrot", "NPK 5-10-10 + Organic Compost - Apply 110kg/hectare");
    }
    void displayAllRecommendations() {
        cout << "\n=== FERTILIZER RECOMMENDATIONS ===" << endl;
        vector<string> crops = {"Wheat", "Rice", "Corn", "Tomato", "Potato", 
                               "Cotton", "Sugarcane", "Soybean", "Onion", "Carrot"};
        for (const string& crop : crops)
            cout << crop << ": " << get(crop) << endl;
    }
};

// ====================== BINARY SEARCH TREE FOR YIELD RECORDS ======================
class YieldRecord {
public:
    int year;
    string cropName;
    double actualYield, expectedYield;
    string season;
    YieldRecord(int y, string crop, double actual, double expected, string s)
        : year(y), cropName(crop), actualYield(actual), expectedYield(expected), season(s) {}
    void display() const {
        cout << year << " - " << cropName << " (" << season << "): "
             << actualYield << " tons (Expected: " << expectedYield << " tons)" << endl;
    }
};

class BSTNode {
public:
    YieldRecord data; BSTNode* left; BSTNode* right;
    BSTNode(const YieldRecord& record) : data(record), left(nullptr), right(nullptr) {}
};

class YieldBST {
private:
    BSTNode* root;
    BSTNode* insertHelper(BSTNode* node, const YieldRecord& record) {
        if (node == nullptr) return new BSTNode(record);
        if (record.year < node->data.year) node->left = insertHelper(node->left, record);
        else if (record.year > node->data.year) node->right = insertHelper(node->right, record);
        else {
            if (record.cropName < node->data.cropName)
                node->left = insertHelper(node->left, record);
            else node->right = insertHelper(node->right, record);
        }
        return node;
    }
    void inOrderHelper(BSTNode* node) const {
        if (node != nullptr) {
            inOrderHelper(node->left);
            node->data.display();
            inOrderHelper(node->right);
        }
    }
    BSTNode* searchHelper(BSTNode* node, int year, const string& cropName) const {
        if (node == nullptr) return nullptr;
        if (year == node->data.year && cropName == node->data.cropName) return node;
        else if (year < node->data.year || (year == node->data.year && cropName < node->data.cropName))
            return searchHelper(node->left, year, cropName);
        else return searchHelper(node->right, year, cropName);
    }
    void clearHelper(BSTNode* node) {
        if (node != nullptr) { clearHelper(node->left); clearHelper(node->right); delete node; }
    }
public:
    YieldBST() : root(nullptr) {}
    ~YieldBST() { clear(); }
    void insert(const YieldRecord& record) { root = insertHelper(root, record); }
    YieldRecord* search(int year, const string& cropName) {
        BSTNode* result = searchHelper(root, year, cropName);
        return result ? &(result->data) : nullptr;
    }
    void displayInOrder() const {
        if (root == nullptr) { cout << "No yield records available." << endl; return; }
        cout << "\n=== YIELD RECORDS (Sorted by Year) ===" << endl; inOrderHelper(root);
    }
    void clear() { clearHelper(root); root = nullptr; }
};

// ====================== GRAPH FOR MARKET CONNECTIONS ======================
class GraphNode {
public:
    string marketName; double pricePerTon, distance;
    GraphNode(string name, double price, double dist) 
        : marketName(name), pricePerTon(price), distance(dist) {}
};

class MarketGraph {
private:
    static const int MAX_MARKETS = 24;
    vector<vector<GraphNode> > adjacencyList;
    vector<string> marketNames;
    int numMarkets;
    int getMarketIndex(const string& marketName) {
        for (int i = 0; i < int(marketNames.size()); i++)
            if (marketNames[i] == marketName) return i;
        return -1;
    }
public:
    MarketGraph() : numMarkets(0) { adjacencyList.resize(MAX_MARKETS); }
    void addMarket(const string& marketName) {
        if (getMarketIndex(marketName) == -1 && numMarkets < MAX_MARKETS) {
            marketNames.push_back(marketName); numMarkets++;
        }
    }
    void addConnection(const string& from, const string& to, double price, double distance) {
        int fromIndex = getMarketIndex(from), toIndex = getMarketIndex(to);
        if (fromIndex != -1 && toIndex != -1) {
            adjacencyList[fromIndex].push_back(GraphNode(to, price, distance));
        }
    }
    void displayMarkets() const {
        cout << "\n=== AVAILABLE MARKETS ===" << endl;
        for (int i = 0; i < int(marketNames.size()); i++) {
            cout << i + 1 << ". " << marketNames[i] << endl;
            cout << "   Connected to: ";
            for (const GraphNode& connection : adjacencyList[i]) {
                cout << connection.marketName << "($" << connection.pricePerTon 
                     << "/ton, " << connection.distance << "km) ";
            } cout << endl;
        }
    }
    pair<string, double> findBestMarket(const string& startMarket, double cropQuantity) {
        int startIndex = getMarketIndex(startMarket);
        if (startIndex == -1) return make_pair("Market not found", 0.0);
        string bestMarket = ""; double bestProfit = -1;
        for (const GraphNode& connection : adjacencyList[startIndex]) {
            double transportCost = connection.distance * 2.5; // $2.5/km/ton
            double revenue = connection.pricePerTon * cropQuantity;
            double profit = revenue - (transportCost * cropQuantity);
            if (profit > bestProfit) { bestProfit = profit; bestMarket = connection.marketName; }
        }
        return make_pair(bestMarket, bestProfit);
    }
    void initializeDefaultMarkets() {
        addMarket("Central Market");
        addMarket("Wholesale Hub");
        addMarket("Export Terminal");
        addMarket("Local Bazaar");
        addMarket("Processing Plant");
        addConnection("Central Market", "Wholesale Hub", 850.0, 25.0);
        addConnection("Central Market", "Local Bazaar", 750.0, 12.0);
        addConnection("Wholesale Hub", "Export Terminal", 950.0, 45.0);
        addConnection("Wholesale Hub", "Processing Plant", 800.0, 30.0);
        addConnection("Local Bazaar", "Processing Plant", 780.0, 18.0);
        addConnection("Export Terminal", "Processing Plant", 900.0, 35.0);
    }
};

// ====================== TRIE FOR CROP SUGGESTIONS ======================
class TrieNode {
public:
    char character;
    vector<TrieNode*> children;
    bool isEndOfWord;
    string cropInfo;
    TrieNode(char c) : character(c), isEndOfWord(false), cropInfo("") {
        children.resize(26, nullptr);
    }
};

class CropTrie {
private:
    TrieNode* root;
    void insertHelper(TrieNode* node, const string& word, const string& info, int index) {
        if (index == int(word.length())) { node->isEndOfWord = true; node->cropInfo = info; return; }
        int charIndex = tolower(word[index]) - 'a';
        if (charIndex < 0 || charIndex >= 26) return;
        if (node->children[charIndex] == nullptr) node->children[charIndex] = new TrieNode(word[index]);
        insertHelper(node->children[charIndex], word, info, index + 1);
    }
    void getSuggestionsHelper(TrieNode* node, string prefix, vector<string>& suggestions) {
        if (node == nullptr) return;
        if (node->isEndOfWord) suggestions.push_back(prefix + " - " + node->cropInfo);
        for (int i = 0; i < 26; i++)
            if (node->children[i] != nullptr)
                getSuggestionsHelper(node->children[i], prefix + char('a' + i), suggestions);
    }
    void clearHelper(TrieNode* node) {
        if (node != nullptr) {
            for (int i = 0; i < 26; i++)
                clearHelper(node->children[i]);
            delete node;
        }
    }
public:
    CropTrie() { root = new TrieNode('0'); initializeCropDatabase(); }
    ~CropTrie() { clearHelper(root); }
    void insert(const string& cropName, const string& cropInfo) {
        insertHelper(root, cropName, cropInfo, 0);
    }
    vector<string> getSuggestions(const string& prefix) {
        vector<string> suggestions; TrieNode* current = root;
        for (int i = 0; i < int(prefix.length()); i++) {
            int charIndex = tolower(prefix[i]) - 'a';
            if (charIndex < 0 || charIndex >= 26) return suggestions;
            if (current->children[charIndex] == nullptr) return suggestions;
            current = current->children[charIndex];
        }
        getSuggestionsHelper(current, prefix, suggestions);
        return suggestions;
    }
    void initializeCropDatabase() {
        insert("wheat", "Winter crop, loamy soil, harvest April-May");
        insert("rice", "Kharif crop, flooded fields, harvest October");
        insert("corn", "Summer crop, well-drained, harvest September");
        insert("tomato", "Year-round, rich soil, harvest in 90-120 days");
        insert("potato", "Winter, sandy loam, harvest March-April");
        insert("cotton", "Kharif, black soil, harvest November-December");
        insert("sugarcane", "Long crop, irrigated, 12-18 months");
        insert("soybean", "Kharif, N-fixer, harvest Sept-Oct");
        insert("onion", "Rabi, well-drained, harvest March-April");
        insert("carrot", "Winter, sandy soil, harvest Feb-March");
        insert("cabbage", "Winter, cool, harvest Dec-Feb");
        insert("spinach", "Winter, quick crop, harvest 40-50 days");
    }
    void displayAllCrops() {
        vector<string> allSuggestions = getSuggestions("");
        cout << "\n=== CROP DATABASE ===" << endl;
        for (int i = 0; i < int(allSuggestions.size()); i++)
            cout << i + 1 << ". " << allSuggestions[i] << endl;
    }
};

// ====================== FILE HANDLER FOR PERSISTENCE ======================
class FileHandler {
private:
    string dataFileName;
public:
    FileHandler(const string& filename) : dataFileName(filename) {}
    void saveCropsToFile(const CropLinkedList& cropList) {
        ofstream file(dataFileName); if (!file.is_open()) 
            throw FileOperationException("Could not open file for writing: " + dataFileName);
        LinkedListNode* current = cropList.getHead();
        while (current != nullptr) {
            file << current->data.toString() << endl; current = current->next;
        } file.close();
    }
    void loadCropsFromFile(CropLinkedList& cropList) {
        ifstream file(dataFileName); if (!file.is_open()) return;
        string line;
        while (getline(file, line)) {
            if (!line.empty()) {
                Crop crop; crop.fromString(line);
                cropList.addCrop(crop);
            }
        } file.close();
    }
    bool fileExists() { ifstream file(dataFileName); return file.good(); }
};

// ====================== MAIN FARMER ASSISTANT SYSTEM ======================
class FarmerAssistant {
private:
    CropLinkedList cropRecords;
    IrrigationQueue irrigationQueue;
    FertilizerStack fertilizerHistory;
    HashMap fertilizerRecommendations;
    YieldBST yieldRecords;
    MarketGraph marketGraph;
    CropTrie cropSuggestions;
    FileHandler fileHandler;

    // ------ Helper Methods ------
    void addNewCrop() {
        string name, season, soilType;
        int plantMonth, harvestMonth;
        double expectedYield;
        cout << "Enter crop name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter season (Kharif/Rabi/Summer): ";
        getline(cin, season);
        cout << "Enter soil type: ";
        getline(cin, soilType);
        cout << "Enter planting month (1-12): ";
        cin >> plantMonth;
        cout << "Enter harvest month (1-12): ";
        cin >> harvestMonth;
        cout << "Enter expected yield (tons): ";
        cin >> expectedYield;
        Crop newCrop(name, season, soilType, plantMonth, harvestMonth, expectedYield);
        cropRecords.addCrop(newCrop);
        cout << "Crop added successfully!\n";
    }

    void searchCrop() {
        string cropName;
        cout << "Enter crop name to search: ";
        cin.ignore();
        getline(cin, cropName);
        Crop* found = cropRecords.findCrop(cropName);
        if (found != nullptr) {
            cout << "\nCrop found:\n";
            found->displayCrop();
        } else {
            cout << "Crop not found!\n";
        }
    }

    void removeCrop() {
        string cropName;
        cout << "Enter crop name to remove: ";
        cin.ignore();
        getline(cin, cropName);
        if (cropRecords.removeCrop(cropName)) {
            cout << "Crop removed successfully!\n";
        } else {
            cout << "Crop not found!\n";
        }
    }

    void updateCropStatus() {
        string cropName, newStatus;
        cout << "Enter crop name: ";
        cin.ignore();
        getline(cin, cropName);
        Crop* crop = cropRecords.findCrop(cropName);
        if (crop != nullptr) {
            cout << "Current status: " << crop->getStatus() << endl;
            cout << "Enter new status (Planning/Planted/Growing/Harvested): ";
            getline(cin, newStatus);
            crop->setStatus(newStatus);
            cout << "Status updated successfully!\n";
        } else {
            cout << "Crop not found!\n";
        }
    }

    void addIrrigationRequest() {
        string cropName, location, time;
        int priority;
        double waterAmount;
        cout << "Enter crop name: ";
        cin.ignore();
        getline(cin, cropName);
        cout << "Enter field location: ";
        getline(cin, location);
        cout << "Enter priority (1-10, 10=highest): ";
        cin >> priority;
        cout << "Enter water amount needed (liters): ";
        cin >> waterAmount;
        cout << "Enter request time: ";
        cin.ignore();
        getline(cin, time);
        irrigationQueue.addRequest(IrrigationRequest(cropName, location, priority, time, waterAmount));
        cout << "Irrigation request added successfully!\n";
    }

    void processIrrigationRequest() {
        try {
            IrrigationRequest request = irrigationQueue.processNextRequest();
            cout << "\nProcessing highest priority request:\n";
            request.displayRequest();
            cout << "Request processed successfully!\n";
        } catch (const InvalidInputException& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    void getFertilizerRecommendation() {
        string cropName;
        cout << "Enter crop name: ";
        cin.ignore();
        getline(cin, cropName);
        string recommendation = fertilizerRecommendations.get(cropName);
        cout << "\nRecommendation for " << cropName << ":\n" << recommendation << endl;
    }

    void applyFertilizer() {
        string cropName, fertilizerType, date;
        double amount;
        cout << "Enter crop name: ";
        cin.ignore();
        getline(cin, cropName);
        cout << "Enter fertilizer type: ";
        getline(cin, fertilizerType);
        cout << "Enter amount (kg): ";
        cin >> amount;
        cout << "Enter application date: ";
        cin.ignore();
        getline(cin, date);
        fertilizerHistory.push(FertilizerApplication(cropName, fertilizerType, amount, date));
        cout << "Fertilizer application recorded successfully!\n";
    }

    void undoLastApplication() {
        try {
            FertilizerApplication undone = fertilizerHistory.pop();
            cout << "\nUndone application:\n";
            undone.display();
        } catch (const InvalidInputException& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    void addYieldRecord() {
        int year;
        string cropName, season;
        double actualYield, expectedYield;
        cout << "Enter year: ";
        cin >> year;
        cout << "Enter crop name: ";
        cin.ignore();
        getline(cin, cropName);
        cout << "Enter season: ";
        getline(cin, season);
        cout << "Enter actual yield (tons): ";
        cin >> actualYield;
        cout << "Enter expected yield (tons): ";
        cin >> expectedYield;
        yieldRecords.insert(YieldRecord(year, cropName, actualYield, expectedYield, season));
        cout << "Yield record added successfully!\n";
    }

    void searchYieldRecord() {
        int year;
        string cropName;
        cout << "Enter year: ";
        cin >> year;
        cout << "Enter crop name: ";
        cin.ignore();
        getline(cin, cropName);
        YieldRecord* record = yieldRecords.search(year, cropName);
        if (record != nullptr) {
            cout << "\nYield record found:\n";
            record->display();
        } else {
            cout << "Yield record not found!\n";
        }
    }

    void findBestMarket() {
        string startMarket;
        double cropQuantity;
        cout << "Enter your location market: ";
        cin.ignore();
        getline(cin, startMarket);
        cout << "Enter crop quantity (tons): ";
        cin >> cropQuantity;
        pair<string, double> result = marketGraph.findBestMarket(startMarket, cropQuantity);
        if (result.second >= 0) {
            cout << "\nBest market: " << result.first << endl;
            cout << "Estimated profit: $" << fixed << setprecision(2) << result.second << endl;
        } else {
            cout << "\nError: " << result.first << endl;
        }
    }

    void addMarketConnection() {
        string from, to;
        double price, distance;
        cout << "Enter source market: ";
        cin.ignore();
        getline(cin, from);
        cout << "Enter destination market: ";
        getline(cin, to);
        cout << "Enter price per ton: $";
        cin >> price;
        cout << "Enter distance (km): ";
        cin >> distance;
        marketGraph.addMarket(from);
        marketGraph.addMarket(to);
        marketGraph.addConnection(from, to, price, distance);
        cout << "Market connection added successfully!\n";
    }

    void searchCropSuggestions() {
        string prefix;
        cout << "Enter crop name prefix: ";
        cin.ignore();
        getline(cin, prefix);
        vector<string> suggestions = cropSuggestions.getSuggestions(prefix);
        if (suggestions.empty()) {
            cout << "No crops found with prefix: " << prefix << endl;
        } else {
            cout << "\nCrop suggestions for '" << prefix << "':\n";
            for (int i = 0; i < int(suggestions.size()); i++) {
                cout << i + 1 << ". " << suggestions[i] << endl;
            }
        }
    }

public:
    FarmerAssistant() : fileHandler("farmer_data.txt") {
        marketGraph.initializeDefaultMarkets();
        loadNorthIndiaDefaults();
        loadData();
    }
    ~FarmerAssistant() { saveData(); }

    void displayMainMenu() {
        cout << "\n" << string(60, '=') << endl;
        cout << "         FARMER'S SMART ASSISTANT v2.0" << endl;
        cout << string(60, '=') << endl;
        cout << "1.  Crop Management (Linked List)" << endl;
        cout << "2.  Irrigation Queue (Priority Queue)" << endl;
        cout << "3.  Fertilizer Management (Stack + HashMap)" << endl;
        cout << "4.  Yield Records (Binary Search Tree)" << endl;
        cout << "5.  Market Analysis (Graph)" << endl;
        cout << "6.  Crop Suggestions (Trie)" << endl;
        cout << "7.  Generate Farm Report" << endl;
        cout << "8.  Save Data" << endl;
        cout << "9.  Exit System" << endl;
        cout << string(60, '-') << endl;
        cout << "Enter your choice: ";
    }

    void run() {
        cout << "Welcome to Farmer's Smart Assistant!\nInitializing all data structures...\n";
        int choice;
        do {
            displayMainMenu();
            cin >> choice;
            switch (choice) {
            case 1: cropManagement(); break;
            case 2: irrigationManagement(); break;
            case 3: fertilizerManagement(); break;
            case 4: yieldManagement(); break;
            case 5: marketAnalysis(); break;
            case 6: cropSuggestionsMenu(); break;
            case 7: generateFarmReport(); break;
            case 8: saveData(); break;
            case 9: cout << "Thank you for using Farmer's Smart Assistant!" << endl; break;
            default: cout << "Invalid choice! Please try again." << endl;
            }
        } while (choice != 9);
    }

    // ----- Menu Section Implementations -----
    void cropManagement() {
        int choice;
        do {
            cout << "\n=== CROP MANAGEMENT ===" << endl;
            cout << "1. Add New Crop" << endl;
            cout << "2. View All Crops" << endl;
            cout << "3. Search Crop" << endl;
            cout << "4. Remove Crop" << endl;
            cout << "5. Update Crop Status" << endl;
            cout << "6. Back to Main Menu" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice) {
            case 1: addNewCrop(); break;
            case 2: cropRecords.displayAllCrops(); break;
            case 3: searchCrop(); break;
            case 4: removeCrop(); break;
            case 5: updateCropStatus(); break;
            case 6: break;
            default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 6);
    }

    void irrigationManagement() {
        int choice;
        do {
            cout << "\n=== IRRIGATION MANAGEMENT ===" << endl;
            cout << "1. Add Irrigation Request" << endl;
            cout << "2. Process Next Request" << endl;
            cout << "3. View All Requests" << endl;
            cout << "4. Back to Main Menu" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice) {
            case 1: addIrrigationRequest(); break;
            case 2: processIrrigationRequest(); break;
            case 3: irrigationQueue.displayAllRequests(); break;
            case 4: break;
            default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 4);
    }

    void fertilizerManagement() {
        int choice;
        do {
            cout << "\n=== FERTILIZER MANAGEMENT ===" << endl;
            cout << "1. Get Fertilizer Recommendation" << endl;
            cout << "2. Apply Fertilizer" << endl;
            cout << "3. Undo Last Application" << endl;
            cout << "4. View Application History" << endl;
            cout << "5. View All Recommendations" << endl;
            cout << "6. Back to Main Menu" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice) {
            case 1: getFertilizerRecommendation(); break;
            case 2: applyFertilizer(); break;
            case 3: undoLastApplication(); break;
            case 4: fertilizerHistory.displayHistory(); break;
            case 5: fertilizerRecommendations.displayAllRecommendations(); break;
            case 6: break;
            default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 6);
    }

    void yieldManagement() {
        int choice;
        do {
            cout << "\n=== YIELD RECORDS MANAGEMENT ===" << endl;
            cout << "1. Add Yield Record" << endl;
            cout << "2. Search Yield Record" << endl;
            cout << "3. View All Yield Records" << endl;
            cout << "4. Back to Main Menu" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice) {
            case 1: addYieldRecord(); break;
            case 2: searchYieldRecord(); break;
            case 3: yieldRecords.displayInOrder(); break;
            case 4: break;
            default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 4);
    }

    void marketAnalysis() {
        int choice;
        do {
            cout << "\n=== MARKET ANALYSIS ===" << endl;
            cout << "1. View Available Markets" << endl;
            cout << "2. Find Best Market for Crop" << endl;
            cout << "3. Add New Market Connection" << endl;
            cout << "4. Back to Main Menu" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice) {
            case 1: marketGraph.displayMarkets(); break;
            case 2: findBestMarket(); break;
            case 3: addMarketConnection(); break;
            case 4: break;
            default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 4);
    }

    void cropSuggestionsMenu() {
        int choice;
        do {
            cout << "\n=== CROP SUGGESTIONS ===" << endl;
            cout << "1. Search Crops by Name" << endl;
            cout << "2. View All Available Crops" << endl;
            cout << "3. Back to Main Menu" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice) {
            case 1: searchCropSuggestions(); break;
            case 2: cropSuggestions.displayAllCrops(); break;
            case 3: break;
            default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 3);
    }

    void generateFarmReport() {
        cout << "\n" << string(70, '=') << endl;
        cout << "                    COMPREHENSIVE FARM REPORT" << endl;
        cout << string(70, '=') << endl;
        cout << "\n1. CROP SUMMARY:\n   Total crops recorded: " << cropRecords.getSize() << endl;
        cout << "\n2. IRRIGATION STATUS:\n   Pending requests: " << irrigationQueue.getSize() << endl;
        cout << "\n3. FERTILIZER APPLICATIONS:\n   Total applications: " << fertilizerHistory.size() << endl;
        cout << "\n4. SYSTEM UTILIZATION:" << endl;
        cout << "   - Linked List (Crops): " << cropRecords.getSize() << " entries" << endl;
        cout << "   - Priority Queue (Irrigation): " << irrigationQueue.getSize() << " pending" << endl;
        cout << "   - Stack (Fertilizer History): " << fertilizerHistory.size() << " applications" << endl;
        cout << "   - HashMap: Active with recommendations" << endl;
        cout << "   - BST: Yield records management active" << endl;
        cout << "   - Graph: Market analysis ready" << endl;
        cout << "   - Trie: Crop suggestions available" << endl;
        cout << "\n5. RECENT ACTIVITY:" << endl;
        if (!fertilizerHistory.isEmpty()) {
            cout << "   Recent fertilizer applications available" << endl;
        }
        if (!irrigationQueue.isEmpty()) {
            cout << "   Irrigation requests pending processing" << endl;
        }
        cout << string(70, '=') << endl;
    }

    void loadNorthIndiaDefaults() {
        marketGraph.addMarket("Azadpur Mandi (Delhi)");
        marketGraph.addMarket("Meerut Mandi");
        marketGraph.addMarket("Agra Mandi");
        marketGraph.addMarket("Karnal Mandi");
        marketGraph.addMarket("Ludhiana Mandi");
        marketGraph.addMarket("Bareilly Mandi");

        marketGraph.addConnection("Azadpur Mandi (Delhi)", "Meerut Mandi", 900.0, 70.0);
        marketGraph.addConnection("Azadpur Mandi (Delhi)", "Agra Mandi", 880.0, 210.0);
        marketGraph.addConnection("Karnal Mandi", "Azadpur Mandi (Delhi)", 920.0, 130.0);
        marketGraph.addConnection("Ludhiana Mandi", "Karnal Mandi", 950.0, 160.0);
        marketGraph.addConnection("Bareilly Mandi", "Azadpur Mandi (Delhi)", 870.0, 260.0);
        marketGraph.addConnection("Meerut Mandi", "Bareilly Mandi", 880.0, 230.0);

        cropRecords.addCrop(Crop("Wheat", "Rabi", "Loamy", 11, 4, 3.8));
        cropRecords.addCrop(Crop("Rice", "Kharif", "Clay loam", 7, 10, 4.2));
        cropRecords.addCrop(Crop("Sugarcane", "Kharif", "Alluvial (irrigated)", 3, 12, 70.0));
        cropRecords.addCrop(Crop("Mustard", "Rabi", "Sandy loam", 10, 2, 1.5));
        cropRecords.addCrop(Crop("Maize", "Kharif", "Well-drained", 7, 9, 3.5));
        cropRecords.addCrop(Crop("Cotton", "Kharif", "Alluvial/black", 6, 11, 2.0));
        cropRecords.addCrop(Crop("Potato", "Rabi", "Sandy loam", 11, 3, 25.0));
        cropRecords.addCrop(Crop("Onion", "Rabi", "Well-drained", 12, 4, 16.0));
        cropRecords.addCrop(Crop("Chickpea", "Rabi", "Loam", 11, 3, 1.2));
        cropRecords.addCrop(Crop("Soybean", "Kharif", "Loam", 7, 10, 1.8));
        cropRecords.addCrop(Crop("Bajra", "Kharif", "Sandy", 7, 10, 1.5));
        cropRecords.addCrop(Crop("Watermelon", "Zaid", "Sandy loam", 3, 6, 20.0));

        irrigationQueue.addRequest(IrrigationRequest("Rice", "Field A (Lowland)", 9, "2025-07-10 06:30", 12000));
        irrigationQueue.addRequest(IrrigationRequest("Sugarcane", "Block B", 8, "2025-06-20 07:00", 20000));
        irrigationQueue.addRequest(IrrigationRequest("Wheat", "Plot C", 6, "2025-12-15 06:00", 8000));
        irrigationQueue.addRequest(IrrigationRequest("Potato", "Plot D", 7, "2025-12-28 06:45", 6000));
        irrigationQueue.addRequest(IrrigationRequest("Mustard", "Plot E", 5, "2026-01-05 07:15", 4000));

        fertilizerRecommendations.insert("Wheat", "Basal DAP 100 kg/ha; Urea split 150 kg/ha tillering + 100 kg/ha booting; ZnSO4 25 kg/ha if deficient");
        fertilizerRecommendations.insert("Rice", "Basal NPK 20:20:0 at transplant; top dress urea at 21 and 42 DAT; maintain 2–3 cm standing water");
        fertilizerRecommendations.insert("Mustard", "NPK 80:40:40 kg/ha; elemental sulfur 20 kg/ha; boron 1 kg/ha on sandy soils");
        fertilizerRecommendations.insert("Sugarcane", "N>250 kg/ha in 3 splits; FYM 10 t/ha; Potash 120 kg/ha for lodging control");
        fertilizerRecommendations.insert("Potato", "NPK 150:80:120 kg/ha; add Ca/Mg; avoid chloride potash near harvest");

        fertilizerHistory.push(FertilizerApplication("Wheat", "Urea", 50, "2025-12-01"));
        fertilizerHistory.push(FertilizerApplication("Wheat", "Urea", 50, "2026-01-10"));
        fertilizerHistory.push(FertilizerApplication("Rice", "DAP", 40, "2025-07-15"));
        fertilizerHistory.push(FertilizerApplication("Sugarcane", "Urea", 80, "2025-06-10"));
        fertilizerHistory.push(FertilizerApplication("Mustard", "NPK 10-26-26", 35, "2025-11-05"));

        yieldRecords.insert(YieldRecord(2021, "Wheat", 4.0, 3.8, "Rabi"));
        yieldRecords.insert(YieldRecord(2022, "Wheat", 3.7, 3.9, "Rabi"));
        yieldRecords.insert(YieldRecord(2023, "Wheat", 4.1, 3.9, "Rabi"));
        yieldRecords.insert(YieldRecord(2021, "Rice", 4.5, 4.2, "Kharif"));
        yieldRecords.insert(YieldRecord(2022, "Rice", 4.2, 4.3, "Kharif"));
        yieldRecords.insert(YieldRecord(2023, "Rice", 4.6, 4.4, "Kharif"));
        yieldRecords.insert(YieldRecord(2021, "Sugarcane", 72.0, 70.0, "Kharif"));
        yieldRecords.insert(YieldRecord(2022, "Sugarcane", 68.0, 71.0, "Kharif"));
        yieldRecords.insert(YieldRecord(2023, "Sugarcane", 75.0, 72.0, "Kharif"));
        yieldRecords.insert(YieldRecord(2022, "Mustard", 1.4, 1.5, "Rabi"));
        yieldRecords.insert(YieldRecord(2023, "Potato", 26.0, 25.0, "Rabi"));

        cropSuggestions.insert("wheat", "Rabi; loamy; UP/Punjab/Haryana");
        cropSuggestions.insert("paddy", "Kharif; irrigated; lowland");
        cropSuggestions.insert("bajra", "Kharif; sandy; arid belts");
        cropSuggestions.insert("mustard", "Rabi; sandy loam; low moisture");
        cropSuggestions.insert("gram", "Rabi; pulses");
        cropSuggestions.insert("arhar", "Kharif; pigeon pea; pulses");
        cropSuggestions.insert("masoor", "Rabi; lentil");
        cropSuggestions.insert("barley", "Rabi; low-input");
        cropSuggestions.insert("cauliflower", "Rabi vegetable");
        cropSuggestions.insert("cabbage", "Winter vegetable");
    }

    void loadData() {
        try { fileHandler.loadCropsFromFile(cropRecords); }
        catch (const FileOperationException& e) {
            cout << "Note: " << e.what() << " (Starting fresh)" << endl;
        }
    }

    void saveData() {
        try { fileHandler.saveCropsToFile(cropRecords); }
        catch (const FileOperationException& e) {
            cout << "Warning: " << e.what() << endl;
        }
    }
};

// ====================== MAIN FUNCTION ======================
int main() {
    try {
        FarmerAssistant assistant;
        assistant.run();  // All menu/interaction logic as before
    } catch (const FarmerException& e) {
        cout << "System Error: " << e.what() << endl;
        return 1;
    } catch (const exception& e) {
        cout << "Unexpected Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}

/*
===============================================================================
                              PROJECT SUMMARY
===============================================================================
- All data structures: Linked List, Heap/Priority Queue, Stack, Hash Map,
  BST, Graph & Trie — implemented by hand
- 10+ classes, OOP, modular design, exception and file handling.
- North India crops, markets, yields, etc. are loaded automatically at startup.
- Menu-driven system for farmers; runs with g++.
===============================================================================
*/

