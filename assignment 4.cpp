#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>

using namespace std;

const int RR = 35;
const int TABLE_SIZE = 11; // 11 + (35 % 5)

// ==========================================
// MANDATORY IDENTIFICATION BANNER
// ==========================================
void displayBanner() {
    time_t now = time(0);
    tm *ltm = localtime(&now);

    char dateStr[30], timeStr[30];
    strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", ltm);
    strftime(timeStr, sizeof(timeStr), "%I:%M:%S %p", ltm);

    cout << "=========================================================\n";
    cout << "             DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                       ASSIGNMENT 4\n\n";
    cout << "Student Name : Abdullah Nasar\n";
    cout << "Roll Number  : F24-0935\n";
    cout << "Date         : " << dateStr << "\n";
    cout << "Time         : " << timeStr << "\n";
    cout << "=========================================================\n\n";
}

// ==========================================
// PART 1: HASH TABLE (CHAINING & LINEAR PROBING)
// ==========================================
struct HashNode {
    string key;
    HashNode* next;
    HashNode(string k) : key(k), next(nullptr) {}
};

int computeAsciiSum(const string& key) {
    int sum = 0;
    for (size_t i = 0; i < key.length(); i++) {
        sum += (int)(unsigned char)key[i];
    }
    return sum;
}

int hashFunction(const string& key) {
    return (computeAsciiSum(key) + RR) % TABLE_SIZE;
}

class ChainingHashTable {
private:
    HashNode* table[TABLE_SIZE];
    int count;
public:
    ChainingHashTable() {
        count = 0;
        for (int i = 0; i < TABLE_SIZE; i++) table[i] = nullptr;
    }

    void insert(const string& key) {
        int idx = hashFunction(key);
        bool collision = (table[idx] != nullptr);
        HashNode* newNode = new HashNode(key);
        if (!table[idx]) {
            table[idx] = newNode;
        } else {
            HashNode* temp = table[idx];
            while (temp->next) temp = temp->next;
            temp->next = newNode;
        }
        count++;
        cout << "Inserted: \"" << key << "\" | ASCII=" << computeAsciiSum(key)
             << " | Index=" << idx << (collision ? " [COLLISION]" : "") << "\n";
    }

    void display() {
        cout << "\n--- Separate Chaining Hash Table ---\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index [" << setw(2) << i << "]: ";
            HashNode* temp = table[i];
            if (!temp) cout << "EMPTY";
            while (temp) {
                cout << "\"" << temp->key << "\"";
                if (temp->next) cout << " -> ";
                temp = temp->next;
            }
            cout << "\n";
        }
        cout << "Load Factor = " << count << " / " << TABLE_SIZE
             << " = " << fixed << setprecision(2) << (double)count / TABLE_SIZE << "\n";
    }

    bool search(const string& key) {
        int idx = hashFunction(key);
        HashNode* temp = table[idx];
        while (temp) {
            if (temp->key == key) return true;
            temp = temp->next;
        }
        return false;
    }

    void remove(const string& key) {
        int idx = hashFunction(key);
        HashNode* temp = table[idx];
        HashNode* prev = nullptr;
        while (temp && temp->key != key) {
            prev = temp;
            temp = temp->next;
        }
        if (!temp) {
            cout << "Key \"" << key << "\" not found for deletion.\n";
            return;
        }
        if (!prev) table[idx] = temp->next;
        else prev->next = temp->next;
        delete temp;
        count--;
        cout << "Deleted \"" << key << "\" from Index " << idx << ".\n";
    }
};

class LinearProbingHashTable {
private:
    string table[TABLE_SIZE];
    bool occupied[TABLE_SIZE];
    int totalCollisions;
public:
    LinearProbingHashTable() {
        totalCollisions = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = "";
            occupied[i] = false;
        }
    }

    void insert(const string& key) {
        int origIdx = hashFunction(key);
        int idx = origIdx;
        int probes = 0;
        while (occupied[idx]) {
            totalCollisions++;
            probes++;
            idx = (idx + 1) % TABLE_SIZE;
        }
        table[idx] = key;
        occupied[idx] = true;
        cout << "Key: \"" << key << "\" | Initial Index=" << origIdx
             << " | Final Index=" << idx << " | Probes=" << probes << "\n";
    }

    void display() {
        cout << "\n--- Linear Probing Hash Table ---\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index [" << setw(2) << i << "]: "
                 << (occupied[i] ? "\"" + table[i] + "\"" : "EMPTY") << "\n";
        }
        cout << "Total Insertion Collisions (Probes): " << totalCollisions << "\n";
    }
};

void runPart1() {
    string places[10] = {
        "Home of Abdullah Nasar",
        "University of Haripur",
        "DHQ Hospital Haripur",
        "Khalabat Township",
        "Tarbela Dam",
        "Khanpur Dam",
        "Sarai Saleh",
        "Haripur Railway Station",
        "Hattar Industrial Estate",
        "Siddique Akbar Chowk"
    };

    cout << "\n================ PART 1: HASHING ================\n";
    ChainingHashTable cht;
    for (int i = 0; i < 10; i++) cht.insert(places[i]);
    cht.display();

    cout << "\nSearch Existing (\"Khanpur Dam\"): "
         << (cht.search("Khanpur Dam") ? "FOUND" : "NOT FOUND") << "\n";
    cout << "Search Missing (\"Ghazi Barotha\"): "
         << (cht.search("Ghazi Barotha") ? "FOUND" : "NOT FOUND") << "\n\n";

    cht.remove("Tarbela Dam");
    cht.display();

    cout << "\n--- Linear Probing Insertion ---\n";
    LinearProbingHashTable lpht;
    for (int i = 0; i < 10; i++) lpht.insert(places[i]);
    lpht.display();
}

// ==========================================
// PART 2: BINARY SEARCH TREE (BST)
// ==========================================
struct BSTNode {
    int key;
    BSTNode *left, *right;
    BSTNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

class BST {
public:
    BSTNode* root;
    BST() : root(nullptr) {}

    BSTNode* insert(BSTNode* node, int k) {
        if (!node) return new BSTNode(k);
        if (k < node->key) node->left = insert(node->left, k);
        else if (k > node->key) node->right = insert(node->right, k);
        return node;
    }

    void inorder(BSTNode* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->key << " ";
        inorder(node->right);
    }

    void preorder(BSTNode* node) {
        if (!node) return;
        cout << node->key << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(BSTNode* node) {
        if (!node) return;
        postorder(node->left);
        postorder(node->right);
        cout << node->key << " ";
    }

    int height(BSTNode* node) {
        if (!node) return -1;
        int lh = height(node->left);
        int rh = height(node->right);
        return (lh > rh ? lh : rh) + 1;
    }

    int findMin(BSTNode* node) {
        while (node && node->left) node = node->left;
        return node ? node->key : -1;
    }

    int findMax(BSTNode* node) {
        while (node && node->right) node = node->right;
        return node ? node->key : -1;
    }

    bool search(BSTNode* node, int k) {
        if (!node) return false;
        if (node->key == k) return true;
        return (k < node->key) ? search(node->left, k) : search(node->right, k);
    }

    BSTNode* minNode(BSTNode* node) {
        while (node && node->left) node = node->left;
        return node;
    }

    BSTNode* deleteNode(BSTNode* node, int k) {
        if (!node) return nullptr;
        if (k < node->key) node->left = deleteNode(node->left, k);
        else if (k > node->key) node->right = deleteNode(node->right, k);
        else {
            if (!node->left) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode* succ = minNode(node->right);
            node->key = succ->key;
            node->right = deleteNode(node->right, succ->key);
        }
        return node;
    }

    void printStructure(BSTNode* node, string prefix = "", bool isLeft = true) {
        if (!node) return;
        cout << prefix << (isLeft ? "|-- " : "\\-- ") << node->key << "\n";
        printStructure(node->left, prefix + (isLeft ? "|   " : "    "), true);
        printStructure(node->right, prefix + (isLeft ? "|   " : "    "), false);
    }
};

void runPart2() {
    cout << "\n================ PART 2: BINARY SEARCH TREE ================\n";
    int keys[10];
    cout << "Generated BST Keys (i = 0..9): ";
    for (int i = 0; i < 10; i++) {
        keys[i] = (RR + 13 * i) % 100;
        cout << keys[i] << " ";
    }
    cout << "\n";

    BST tree;
    for (int i = 0; i < 10; i++) tree.root = tree.insert(tree.root, keys[i]);

    cout << "\nBST Structure (Before Deletion):\n";
    tree.printStructure(tree.root, "", false);

    cout << "\nInorder Traversal  : "; tree.inorder(tree.root); cout << "\n";
    cout << "Preorder Traversal : "; tree.preorder(tree.root); cout << "\n";
    cout << "Postorder Traversal: "; tree.postorder(tree.root); cout << "\n";
    cout << "Tree Height (Edges): " << tree.height(tree.root) << "\n";
    cout << "Smallest Key       : " << tree.findMin(tree.root) << "\n";
    cout << "Largest Key        : " << tree.findMax(tree.root) << "\n";
    cout << "Search key_5 (" << keys[5] << ")   : "
         << (tree.search(tree.root, keys[5]) ? "FOUND" : "NOT FOUND") << "\n";

    cout << "\nDeleting Root Node (" << keys[0] << ")...\n";
    tree.root = tree.deleteNode(tree.root, keys[0]);
cout << "Updated BST Structure:\n";
tree.printStructure(tree.root, "", false);
cout << "Updated Inorder Traversal: "; tree.inorder(tree.root); cout << "\n";
}
// ==========================================
// PART 3 & 4: GRAPH, BFS, DFS, MIN-HEAP & DIJKSTRA
// ==========================================
struct AdjNode {
int dest;
double weight;
AdjNode* next;
AdjNode(int d, double w) : dest(d), weight(w), next(nullptr) {}
};
struct HeapItem {
double dist;
int vertex;
};
class MinHeap {
private:
HeapItem arr[100];
int size;
bool isSmaller(HeapItem a, HeapItem b) {
if (a.dist != b.dist) return a.dist < b.dist;
return a.vertex < b.vertex;
}
void swapItems(int i, int j) {
HeapItem temp = arr[i];
arr[i] = arr[j];
arr[j] = temp;
}
void heapifyUp(int idx) {
while (idx > 0) {
int parent = (idx - 1) / 2;
if (isSmaller(arr[idx], arr[parent])) {
swapItems(idx, parent);
idx = parent;
} else break;
}
}
void heapifyDown(int idx) {
while (true) {
int smallest = idx;
int left = 2 * idx + 1;
int right = 2 * idx + 2;
if (left < size && isSmaller(arr[left], arr[smallest])) smallest = left;
if (right < size && isSmaller(arr[right], arr[smallest])) smallest = right;
if (smallest != idx) {
swapItems(idx, smallest);
idx = smallest;
} else break;
}
}
public:
MinHeap() : size(0) {}
bool isEmpty() { return size == 0; }
void insert(double d, int v) {
arr[size].dist = d;
arr[size].vertex = v;
heapifyUp(size);
size++;
}
HeapItem extractMin() {
HeapItem root = arr[0];
arr[0] = arr[size - 1];
size--;
if (size > 0) heapifyDown(0);
return root;
}
void display() {
cout << "[ ";
for (int i = 0; i < size; i++) {
cout << "(" << arr[i].dist << " km, V" << arr[i].vertex << ") ";
}
cout << "]\n";
}
};
class CityGraph {
private:
string names[7];
AdjNode* adj[7];
void addDirectedEdge(int u, int v, double w) {
AdjNode* newNode = new AdjNode(v, w);
// Insert in alphabetical order of destination location name
if (!adj[u] || names[v] < names[adj[u]->dest]) {
newNode->next = adj[u];
adj[u] = newNode;
} else {
AdjNode* curr = adj[u];
while (curr->next && names[curr->next->dest] < names[v]) {
curr = curr->next;
}
newNode->next = curr->next;
curr->next = newNode;
}
}
void dfsHelper(int u, bool visited[]) {
visited[u] = true;
cout << u << " (" << names[u] << ") -> ";
AdjNode* curr = adj[u];
while (curr) {
if (!visited[curr->dest]) dfsHelper(curr->dest, visited);
curr = curr->next;
}
}
public:
CityGraph() {
names[0] = "University of Haripur";
names[1] = "DHQ Hospital Haripur";
names[2] = "Haripur Railway Station";
names[3] = "Khalabat Township";
names[4] = "Sarai Saleh";
names[5] = "Hattar Industrial Estate";
names[6] = "Khanpur Dam";
for (int i = 0; i < 7; i++) adj[i] = nullptr;
}
void addRoad(int u, int v, double w) {
addDirectedEdge(u, v, w);
addDirectedEdge(v, u, w);
}
void displayGraph() {
cout << "\n--- Vertices (Haripur Locations) ---\n";
for (int i = 0; i < 7; i++) cout << "Vertex " << i << ": " << names[i] << "\n";
cout << "\n--- Adjacency List (Alphabetical Neighbours) ---\n";
for (int i = 0; i < 7; i++) {
cout << "[" << i << "] " << names[i] << " -> ";
AdjNode* curr = adj[i];
while (curr) {
cout << names[curr->dest] << " (" << curr->weight << " km)";
if (curr->next) cout << ", ";
curr = curr->next;
}
cout << "\n";
}
}
void bfs(int start) {
bool visited[7] = {false};
int queue[20], front = 0, rear = 0;
visited[start] = true;
queue[rear++] = start;
cout << "\nBFS Order from Vertex " << start << ": ";
while (front < rear) {
int u = queue[front++];
cout << u << " (" << names[u] << ")";
AdjNode* curr = adj[u];
while (curr) {
if (!visited[curr->dest]) {
visited[curr->dest] = true;
queue[rear++] = curr->dest;
}
curr = curr->next;
}
if (front < rear) cout << " -> ";
}
cout << "\n";
}
void dfs(int start) {
bool visited[7] = {false};
cout << "DFS Order from Vertex " << start << ": ";
dfsHelper(start, visited);
cout << "END\n";
}
void dijkstra(int start, int target) {
double dist[7];
int pred[7];
for (int i = 0; i < 7; i++) {
dist[i] = 1e9;
pred[i] = -1;
}
MinHeap pq;
dist[start] = 0.0;
pq.insert(0.0, start);
int opCount = 0;
cout << "\n--- First 5 Min-Heap Operations During Dijkstra ---\n";
while (!pq.isEmpty()) {
HeapItem top = pq.extractMin();
opCount++;
if (opCount <= 5) {
cout << "Op " << opCount << ": extractMin() -> (" << top.dist << " km, V" << top.vertex << ") | Heap: ";
pq.display();
}
int u = top.vertex;
if (top.dist > dist[u]) continue;
AdjNode* curr = adj[u];
while (curr) {
int v = curr->dest;
double w = curr->weight;
if (dist[u] + w < dist[v]) {
dist[v] = dist[u] + w;
pred[v] = u;
pq.insert(dist[v], v);
opCount++;
if (opCount <= 5) {
cout << "Op " << opCount << ": insert(" << dist[v] << " km, V" << v << ") | Heap: ";
pq.display();
}
}
curr = curr->next;
}
}
cout << "\n--- Shortest Distances from Vertex " << start << " (" << names[start] << ") ---\n";
for (int i = 0; i < 7; i++) {
cout << "To [" << i << "] " << setw(25) << left << names[i] << ": " << dist[i] << " km\n";
}
cout << "\n--- Shortest Path to Destination Vertex " << target << " (" << names[target] << ") ---\n";
int path[10], pathLen = 0;
for (int at = target; at != -1; at = pred[at]) path[pathLen++] = at;
for (int i = pathLen - 1; i >= 0; i--) {
cout << path[i] << " (" << names[path[i]] << ")";
if (i > 0) cout << " -> ";
}
cout << "\nTotal Distance: " << dist[target] << " km\n";
}
};
void runPart3And4() {
cout << "\n================ PART 3 & 4: GRAPH & DIJKSTRA ================\n";
CityGraph g;
g.addRoad(0, 1, 5.7);
g.addRoad(0, 2, 4.6);
g.addRoad(0, 3, 7.5);
g.addRoad(0, 4, 8.6);
g.addRoad(0, 5, 13.2);
g.addRoad(1, 2, 4.1);
g.addRoad(1, 3, 4.3);
g.addRoad(2, 4, 6.0);
g.addRoad(2, 5, 16.9);
g.addRoad(4, 6, 31.4);
g.addRoad(5, 6, 19.7);
int startVertex = RR % 7;       // 0
int destVertex = (RR + 3) % 7;  // 3
g.displayGraph();
g.bfs(startVertex);
g.dfs(startVertex);
g.dijkstra(startVertex, destVertex);
}
// ==========================================
// PART 5: TOPOLOGICAL SORTING & CYCLE DETECTION
// ==========================================
void runTopologicalSort(int adj[6][6], string courses[6]) {
int indegree[6] = {0};
for (int u = 0; u < 6; u++) {
for (int v = 0; v < 6; v++) {
if (adj[u][v] == 1) indegree[v]++;
}
}
int queue[20], front = 0, rear = 0;
for (int i = 0; i < 6; i++) {
if (indegree[i] == 0) queue[rear++] = i;
}
int order[6], processed = 0;
while (front < rear) {
int u = queue[front++];
order[processed++] = u;
for (int v = 0; v < 6; v++) {
if (adj[u][v] == 1) {
indegree[v]--;
if (indegree[v] == 0) queue[rear++] = v;
}
}
}
if (processed < 6) {
cout << "RESULT: Cycle Detected! Only " << processed << " of 6 courses processed. No valid topological ordering exists.\n";
} else {
cout << "RESULT: Valid Topological Ordering:\n";
for (int i = 0; i < 6; i++) {
cout << (i + 1) << ". " << courses[order[i]] << "\n";
}
}
}
void runPart5() {
cout << "\n================ PART 5: TOPOLOGICAL SORTING ================\n";
string courses[6] = {
"Programming Fundamentals",
"Object-Oriented Programming",
"Data Structures",
"Algorithms",
"Database Systems",
"Software Engineering"
};
int adj[6][6] = {0};
// 6 Directed Dependency Edges (A -> B means A before B)
adj[0][1] = 1; // PF -> OOP
adj[1][2] = 1; // OOP -> DS
adj[2][3] = 1; // DS -> Algorithms
adj[1][4] = 1; // OOP -> Database Systems
adj[4][5] = 1; // Database Systems -> Software Engineering
adj[2][5] = 1; // DS -> Software Engineering
cout << "--- Step 1: Running Kahn's Algorithm on DAG ---\n";
runTopologicalSort(adj, courses);
cout << "\n--- Step 2: Adding Reverse Edge (OOP -> PF) to Create Cycle ---\n";
adj[1][0] = 1;
runTopologicalSort(adj, courses);
}
// ==========================================
// MAIN MENU
// ==========================================
int main() {
displayBanner();
int choice;
do {
cout << "\n================ ASSIGNMENT 4 MENU ================\n";
cout << "1. Part 1: Hash Table (Chaining & Linear Probing)\n";
cout << "2. Part 2: Binary Search Tree (BST)\n";
cout << "3. Part 3 & 4: Graph (BFS/DFS) & Dijkstra's Algorithm\n";
cout << "4. Part 5: Topological Sorting & Cycle Detection\n";
cout << "5. Run All Parts Sequentially\n";
cout << "0. Exit\n";
cout << "Enter your choice: ";
cin >> choice;
switch (choice) {
case 1: runPart1(); break;
case 2: runPart2(); break;
case 3: runPart3And4(); break;
case 4: runPart5(); break;
case 5:
runPart1();
runPart2();
runPart3And4();
runPart5();
break;
case 0: cout << "Exiting program...\n"; break;
default: cout << "Invalid choice. Try again.\n";
}
} while (choice != 0);
return 0;
}