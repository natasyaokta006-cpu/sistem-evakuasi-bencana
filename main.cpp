#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <stack>
#include <algorithm>
#include <limits>
using namespace std;

struct Node {
    string code, name, type;
};

struct Edge {
    int to;
    int meters;
    bool blocked = false;
};

class EvacGraph {
private:
    vector<Node> nodes;
    vector<vector<Edge>> adj;
    unordered_map<string, int> index;

    void rebuildIndex() {
        index.clear();
        for (int i = 0; i < (int)nodes.size(); ++i)
            index[nodes[i].code] = i;
    }

public:
    int size() const { return (int)nodes.size(); }

    int searchNode(const string& code) const {
        auto it = index.find(code);
        return it == index.end() ? -1 : it->second;
    }

    const Node& getNode(int id) const { return nodes.at(id); }

    bool addNode(const Node& node) {
        if (node.code.empty() || node.name.empty() ||
            searchNode(node.code) != -1) return false;
        nodes.push_back(node);
        adj.emplace_back();
        rebuildIndex();
        return true;
    }

    bool deleteNode(const string& code) {
        int id = searchNode(code);
        if (id == -1) return false;
        nodes.erase(nodes.begin() + id);
        adj.erase(adj.begin() + id);
        for (auto& edges : adj) {
            edges.erase(remove_if(edges.begin(), edges.end(),
                [id](const Edge& e) { return e.to == id; }), edges.end());
            for (auto& e : edges) if (e.to > id) --e.to;
        }
        rebuildIndex();
        return true;
    }

    bool addEdge(const string& from, const string& to, int meters) {
        int a = searchNode(from), b = searchNode(to);
        if (a == -1 || b == -1 || a == b || meters <= 0) return false;
        for (const auto& e : adj[a]) if (e.to == b) return false;
        adj[a].push_back({b, meters, false});
        adj[b].push_back({a, meters, false});
        return true;
    }

    bool setBlocked(const string& from, const string& to, bool blocked) {
        int a = searchNode(from), b = searchNode(to);
        if (a == -1 || b == -1) return false;
        bool found = false;
        for (auto& e : adj[a]) if (e.to == b) { e.blocked = blocked; found = true; }
        for (auto& e : adj[b]) if (e.to == a) e.blocked = blocked;
        return found;
    }

    int distanceBetween(int a, int b) const {
        for (const auto& e : adj.at(a)) if (e.to == b) return e.meters;
        return 0;
    }

    int pathDistance(const vector<int>& path) const {
        int total = 0;
        for (int i = 1; i < (int)path.size(); ++i)
            total += distanceBetween(path[i - 1], path[i]);
        return total;
    }

    void displayGraph() const {
        cout << "\\n=== DATA LOKASI DAN JALUR ===\\n";
        for (int i = 0; i < size(); ++i) {
            cout << nodes[i].code << " - " << nodes[i].name
                 << " (" << nodes[i].type << ")\\n  Terhubung: ";
            if (adj[i].empty()) cout << "belum ada jalur";
            for (int j = 0; j < (int)adj[i].size(); ++j) {
                const auto& e = adj[i][j];
                cout << nodes[e.to].code << " (" << e.meters << " m";
                if (e.blocked) cout << ", DITUTUP";
                cout << ")";
                if (j + 1 < (int)adj[i].size()) cout << ", ";
            }
            cout << '\\n';
        }
    }

    // BFS + Queue: mencari jalur dengan jumlah sisi paling sedikit.
    vector<int> bfs(const string& startCode, const string& goalCode) const {
        int start = searchNode(startCode), goal = searchNode(goalCode);
        if (start == -1 || goal == -1) return {};
        vector<bool> visited(size(), false);
        vector<int> parent(size(), -1);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        while (!q.empty()) {
            int current = q.front(); q.pop();
            if (current == goal) break;
            for (const auto& e : adj[current]) {
                if (!e.blocked && !visited[e.to]) {
                    visited[e.to] = true;
                    parent[e.to] = current;
                    q.push(e.to);
                }
            }
        }
        if (!visited[goal]) return {};
        vector<int> path;
        for (int at = goal; at != -1; at = parent[at]) path.push_back(at);
        reverse(path.begin(), path.end());
        return path;
    }

    // DFS + Stack: menelusuri jalur alternatif sederhana (maksimal 8).
    vector<vector<int>> dfs(const string& startCode, const string& goalCode,
                            int maxPaths = 8) const {
        int start = searchNode(startCode), goal = searchNode(goalCode);
        vector<vector<int>> results;
        if (start == -1 || goal == -1) return results;
        stack<vector<int>> st;
        st.push({start});
        while (!st.empty() && (int)results.size() < maxPaths) {
            vector<int> path = st.top(); st.pop();
            int current = path.back();
            if (current == goal) { results.push_back(path); continue; }
            for (int i = (int)adj[current].size() - 1; i >= 0; --i) {
                const auto& e = adj[current][i];
                if (e.blocked) continue;
                if (find(path.begin(), path.end(), e.to) == path.end()) {
                    vector<int> nextPath = path;
                    nextPath.push_back(e.to);
                    st.push(nextPath);
                }
            }
        }
        return results;
    }
};

void printPath(const EvacGraph& graph, const vector<int>& path) {
    if (path.empty()) { cout << "Jalur tidak ditemukan.\\n"; return; }
    for (int i = 0; i < (int)path.size(); ++i) {
        cout << graph.getNode(path[i]).name;
        if (i + 1 < (int)path.size()) cout << " -> ";
    }
    cout << "\\nJumlah langkah: " << path.size() - 1
         << "\\nPerkiraan jarak: " << graph.pathDistance(path) << " meter\\n";
}

void inputLocation(EvacGraph& graph) {
    Node n;
    cout << "Kode lokasi: "; cin >> n.code;
    cin.ignore(numeric_limits<streamsize>::max(), '\\n');
    cout << "Nama lokasi: "; getline(cin, n.name);
    cout << "Jenis lokasi: "; getline(cin, n.type);
    cout << (graph.addNode(n) ? "Lokasi berhasil ditambahkan.\\n"
                              : "Gagal. Kode mungkin sudah digunakan.\\n");
}

int main() {
    EvacGraph graph;
    graph.addNode({"A", "Permukiman Warga", "Titik awal"});
    graph.addNode({"B", "Persimpangan Utara", "Persimpangan"});
    graph.addNode({"C", "Balai Desa", "Fasilitas umum"});
    graph.addNode({"D", "Sekolah", "Fasilitas umum"});
    graph.addNode({"E", "Puskesmas", "Fasilitas kesehatan"});
    graph.addNode({"F", "Tempat Pengungsian", "Titik tujuan"});
    graph.addEdge("A", "B", 100);
    graph.addEdge("A", "C", 150);
    graph.addEdge("B", "D", 120);
    graph.addEdge("C", "D", 100);
    graph.addEdge("C", "E", 200);
    graph.addEdge("D", "F", 180);
    graph.addEdge("E", "F", 120);

    int choice;
    do {
        cout << "\\n===== SISTEM PENCARIAN JALUR EVAKUASI BENCANA =====\\n"
             << "1. Tampilkan data lokasi dan jalur\\n"
             << "2. Cari jalur evakuasi (BFS)\\n"
             << "3. Cari jalur alternatif (DFS)\\n"
             << "4. Tambah lokasi\\n"
             << "5. Hapus lokasi\\n"
             << "6. Cari lokasi\\n"
             << "7. Tambah hubungan jalan\\n"
             << "8. Blokir / buka jalan (simulasi banjir)\\n"
             << "0. Keluar\\nPilih menu: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\\n');
            cout << "Masukkan angka yang benar.\\n";
            continue;
        }
        string from, to;
        int meters;
        switch (choice) {
            case 1: graph.displayGraph(); break;
            case 2:
                cout << "Kode lokasi awal: "; cin >> from;
                cout << "Kode tujuan: "; cin >> to;
                cout << "\\nHASIL BFS:\\n";
                printPath(graph, graph.bfs(from, to));
                break;
            case 3: {
                cout << "Kode lokasi awal: "; cin >> from;
                cout << "Kode tujuan: "; cin >> to;
                auto paths = graph.dfs(from, to);
                cout << "\\nHASIL DFS (maksimal 8 jalur alternatif):\\n";
                if (paths.empty()) cout << "Jalur tidak ditemukan.\\n";
                for (int i = 0; i < (int)paths.size(); ++i) {
                    cout << "Alternatif " << i + 1 << ": ";
                    printPath(graph, paths[i]);
                }
                break;
            }
            case 4: inputLocation(graph); break;
            case 5:
                cout << "Kode lokasi yang dihapus: "; cin >> from;
                cout << (graph.deleteNode(from) ? "Lokasi berhasil dihapus.\\n"
                                                : "Lokasi tidak ditemukan.\\n");
                break;
            case 6: {
                cout << "Kode lokasi yang dicari: "; cin >> from;
                int id = graph.searchNode(from);
                if (id == -1) cout << "Lokasi tidak ditemukan.\\n";
                else {
                    const auto& n = graph.getNode(id);
                    cout << "Ditemukan: " << n.code << " - " << n.name
                         << " (" << n.type << ")\\n";
                }
                break;
            }
            case 7:
                cout << "Kode lokasi pertama: "; cin >> from;
                cout << "Kode lokasi kedua: "; cin >> to;
                cout << "Jarak jalan (meter): "; cin >> meters;
                cout << (graph.addEdge(from, to, meters)
                    ? "Hubungan jalan berhasil ditambahkan.\\n"
                    : "Gagal menambahkan jalan.\\n");
                break;
            case 8: {
                cout << "Kode lokasi pertama: "; cin >> from;
                cout << "Kode lokasi kedua: "; cin >> to;
                cout << "Status (1 = blokir, 0 = buka): ";
                int status; cin >> status;
                if (status != 0 && status != 1)
                    cout << "Status harus 0 atau 1.\\n";
                else
                    cout << (graph.setBlocked(from, to, status == 1)
                        ? "Status jalan berhasil diubah.\\n"
                        : "Jalan tidak ditemukan.\\n");
                break;
            }
            case 0:
                cout << "Program selesai. Ikuti informasi resmi petugas saat darurat.\\n";
                break;
            default: cout << "Menu tidak tersedia.\\n";
        }
    } while (choice != 0);
    return 0;
}
