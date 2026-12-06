#include <iostream>
using namespace std;

const int MAXV = 40;
const int MAXE = MAXV * (MAXV - 1) / 2;
const int NAMELEN = 12;
const int BUFLEN = 64;

struct Graph {
    int  n;
    char name[MAXV][NAMELEN];
    int  adj[MAXV][MAXV];
};

struct BipResult {
    bool bipartite;
    int  color[MAXV];
    int  cycle[MAXV];
    int  cycLen;
};

struct Edge {
    int u, v, w;
};

struct UnionFind {
    int parent[MAXV], rnk[MAXV];

    // Initialize disjoint sets
    void init(int n) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rnk[i] = 0;
        }
    }

    // Find set representative
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    // Merge two disjoint sets
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            return false;
        }
        if (rnk[a] < rnk[b]) {
            int t = a;
            a = b;
            b = t;
        }
        parent[b] = a;
        if (rnk[a] == rnk[b]) {
            rnk[a]++;
        }
        return true;
    }
};

struct IntQueue {
    int data[MAXV + 1];
    int head, tail;

    // Reset queue pointers
    void init() {
        head = tail = 0;
    }

    // Check if queue empty
    bool empty() const {
        return head == tail;
    }

    // Push element to queue
    void push(int x) {
        data[tail++] = x;
    }

    // Pop front queue element
    int pop() {
        return data[head++];
    }
};

// Swap two integer values
void swapInt(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
}

// Return C-string length
int slen(const char* s) {
    int i = 0;
    while (s[i] != '\0') {
        i++;
    }
    return i;
}

// Copy C-string buffer
void scopy(char* dst, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

// Compare two C-strings
bool sequal(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        i++;
    }
    return a[i] == b[i];
}

// Convert integer to string
void intToStr(int x, char* out) {
    char tmp[16];
    int len = 0;
    if (x == 0) {
        tmp[len++] = '0';
    }
    while (x > 0) {
        tmp[len++] = (char)('0' + x % 10);
        x /= 10;
    }
    for (int i = 0; i < len; i++) {
        out[i] = tmp[len - 1 - i];
    }
    out[len] = '\0';
}

// Print k blank spaces
void spaces(int k) {
    for (int i = 0; i < k; i++) {
        cout << ' ';
    }
}

// Print right-aligned string
void padRight(const char* s, int width) {
    spaces(width - slen(s));
    cout << s;
}

// Print right-aligned integer
void padInt(int x, int width) {
    char b[16];
    intToStr(x, b);
    padRight(b, width);
}

// Return larger integer
int maxInt(int a, int b) {
    return a > b ? a : b;
}

// Read whitespace-separated token
void readToken(char* buf) {
    char c;
    while (true) {
        if (!cin.get(c)) {
            throw 0;
        }
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            break;
        }
    }
    int len = 0;
    while (true) {
        if (len < BUFLEN - 1) {
            buf[len++] = c;
        }
        if (!cin.get(c)) {
            break;
        }
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            break;
        }
    }
    buf[len] = '\0';
}

// Read validated integer input
int readInt(const char* prompt, int lo, int hi) {
    char buf[BUFLEN];
    while (true) {
        cout << prompt;
        readToken(buf);
        int len = slen(buf);
        bool ok = (len > 0 && len <= 9);
        long v = 0;
        for (int i = 0; ok && i < len; i++) {
            if (buf[i] < '0' || buf[i] > '9') {
                ok = false;
            }
            else {
                v = v * 10 + (buf[i] - '0');
            }
        }
        if (!ok) {
            cout << "  Invalid: please enter a whole number.\n";
            continue;
        }
        if (v < lo || v > hi) {
            cout << "  Invalid: enter a number between " << lo << " and " << hi << ".\n";
            continue;
        }
        return (int)v;
    }
}

// Find vertex index within limit
int indexOfN(const Graph& g, const char* s, int count) {
    for (int i = 0; i < count; i++) {
        if (sequal(g.name[i], s)) {
            return i;
        }
    }
    return -1;
}

// Find vertex index
int indexOf(const Graph& g, const char* s) {
    return indexOfN(g, s, g.n);
}

// Extract unique graph edges
int edgeList(const Graph& g, Edge* out) {
    int m = 0;
    for (int i = 0; i < g.n; i++) {
        for (int j = i + 1; j < g.n; j++) {
            if (g.adj[i][j]) {
                out[m].u = i;
                out[m].v = j;
                out[m].w = 0;
                m++;
            }
        }
    }
    return m;
}

// Print formatted edge label
void printEdge(const Graph& g, int u, int v) {
    cout << g.name[u] << "-" << g.name[v];
}

// Return edge label length
int edgeLabelLen(const Graph& g, int u, int v) {
    return slen(g.name[u]) + 1 + slen(g.name[v]);
}

// Print formatted adjacency matrix
void printMatrix(const Graph& g, const int M[MAXV][MAXV], const char* title) {
    int wd = 3;
    for (int i = 0; i < g.n; i++) {
        wd = maxInt(wd, slen(g.name[i]) + 1);
    }
    cout << title << "\n";
    spaces(wd);
    for (int j = 0; j < g.n; j++) {
        padRight(g.name[j], wd);
    }
    cout << "\n";
    for (int i = 0; i < g.n; i++) {
        padRight(g.name[i], wd);
        for (int j = 0; j < g.n; j++) {
            padInt(M[i][j], wd);
        }
        cout << "\n";
    }
}

// Print vertex and edge summary
void printSummary(const Graph& g) {
    Edge e[MAXE];
    int m = edgeList(g, e);
    cout << "Graph: " << g.n << " vertices, " << m << " edges\nEdges: ";
    for (int i = 0; i < m; i++) {
        printEdge(g, e[i].u, e[i].v);
        if (i + 1 < m) {
            cout << ", ";
        }
    }
    if (m == 0) {
        cout << "(none)";
    }
    cout << "\n";
}

// Print formatted vertex set
void printSet(const Graph& g, const int* v, int cnt) {
    cout << "{";
    for (int i = 0; i < cnt; i++) {
        cout << g.name[v[i]];
        if (i + 1 < cnt) {
            cout << ", ";
        }
    }
    cout << "}";
}

// Print two bipartite sets
void printSets(const Graph& g, const int* color) {
    int a[MAXV], b[MAXV], na = 0, nb = 0;
    for (int i = 0; i < g.n; i++) {
        if (color[i] == 0) {
            a[na++] = i;
        }
        else {
            b[nb++] = i;
        }
    }
    cout << "  Set 1 = ";
    printSet(g, a, na);
    cout << "\n  Set 2 = ";
    printSet(g, b, nb);
    cout << "\n";
}

// Add undirected graph edge
void addEdge(Graph& g, int u, int v) {
    g.adj[u][v] = g.adj[v][u] = 1;
}

// Remove undirected graph edge
void removeEdge(Graph& g, int u, int v) {
    g.adj[u][v] = g.adj[v][u] = 0;
}

// Reset graph adjacency matrix
void clearGraph(Graph& g, int n) {
    g.n = n;
    for (int i = 0; i < MAXV; i++) {
        for (int j = 0; j < MAXV; j++) {
            g.adj[i][j] = 0;
        }
    }
}

// Read custom user graph
void readGraph(Graph& g) {
    int n = readInt("Enter number of vertices (1-15): ", 1, 15);
    clearGraph(g, n);
    int maxE = n * (n - 1) / 2;
    char prompt[64] = "Enter number of edges (0-";
    char num[16];
    intToStr(maxE, num);
    int p = slen(prompt);
    scopy(prompt + p, num);
    p = slen(prompt);
    scopy(prompt + p, "): ");
    int m = readInt(prompt, 0, maxE);

    cout << "Enter the names of the " << n << " vertices (e.g. A B C   or   S1 S2 C1):\n";
    char buf[BUFLEN];
    for (int i = 0; i < n; i++) {
        while (true) {
            cout << "  Vertex " << i + 1 << ": ";
            readToken(buf);
            if (slen(buf) >= NAMELEN) {
                cout << "  Invalid: name too long (max " << NAMELEN - 1 << " characters).\n";
                continue;
            }
            if (indexOfN(g, buf, i) != -1) {
                cout << "  Invalid: name already used.\n";
                continue;
            }
            scopy(g.name[i], buf);
            break;
        }
    }

    char b2[BUFLEN];
    for (int k = 0; k < m; k++) {
        while (true) {
            cout << "Edge " << k + 1 << " (two vertex names): ";
            readToken(buf);
            readToken(b2);
            int u = indexOf(g, buf);
            int v = indexOf(g, b2);
            if (u == -1 || v == -1) {
                cout << "  Invalid: unknown vertex name.\n";
                continue;
            }
            if (u == v) {
                cout << "  Invalid: self-loops are not allowed.\n";
                continue;
            }
            if (g.adj[u][v]) {
                cout << "  Invalid: edge already entered.\n";
                continue;
            }
            addEdge(g, u, v);
            break;
        }
    }
}

// Load predefined graph data
void loadGraph(Graph& g, const char* names[], int n, const char* edges[][2], int m) {
    clearGraph(g, n);
    for (int i = 0; i < n; i++) {
        scopy(g.name[i], names[i]);
    }
    for (int k = 0; k < m; k++) {
        addEdge(g, indexOf(g, edges[k][0]), indexOf(g, edges[k][1]));
    }
}

// Load test graph 1
void testGraph1(Graph& g) {
    const char* names[] = { "A", "B", "C", "D", "E", "F", "G" };
    const char* edges[][2] = {
        {"A", "B"}, {"A", "C"}, {"B", "D"}, {"C", "D"},
        {"D", "E"}, {"E", "F"}, {"E", "G"}, {"F", "G"}
    };
    loadGraph(g, names, 7, edges, 8);
}

// Load test graph 2
void testGraph2(Graph& g) {
    const char* names[] = { "S1", "S2", "S3", "C1", "C2", "C3", "C4" };
    const char* edges[][2] = {
        {"S1", "C1"}, {"S1", "C2"}, {"S2", "C2"}, {"S3", "C3"}, {"S3", "C4"}
    };
    loadGraph(g, names, 7, edges, 5);
}

// Generate unique vertex name
void freshName(const Graph& g, char* out) {
    bool single = true;
    char mx = 0;
    for (int i = 0; i < g.n; i++) {
        if (slen(g.name[i]) != 1) {
            single = false;
        }
        else if (g.name[i][0] > mx) {
            mx = g.name[i][0];
        }
    }
    if (single && mx != 0) {
        char limit = (mx >= 'a' && mx <= 'z') ? 'z' : 'Z';
        for (char c = (char)(mx + 1); c <= limit; c++) {
            char t[2] = { c, '\0' };
            if (indexOf(g, t) == -1) {
                scopy(out, t);
                return;
            }
        }
    }
    for (int k = g.n + 1;; k++) {
        char num[16];
        intToStr(k, num);
        out[0] = 'V';
        scopy(out + 1, num);
        if (indexOf(g, out) == -1) {
            return;
        }
    }
}

// Subdivide edge with vertex
int subdivide(Graph& g, int u, int v, const char* newName) {
    if (g.n >= MAXV) {
        return -1;
    }
    removeEdge(g, u, v);
    int h = g.n;
    g.n++;
    scopy(g.name[h], newName);
    for (int i = 0; i < g.n; i++) {
        g.adj[h][i] = g.adj[i][h] = 0;
    }
    addEdge(g, u, h);
    addEdge(g, h, v);
    return h;
}

// Count connected graph components
int countComponents(const Graph& g, int* comp) {
    for (int i = 0; i < g.n; i++) {
        comp[i] = -1;
    }
    int c = 0;
    IntQueue q;
    for (int s = 0; s < g.n; s++) {
        if (comp[s] != -1) {
            continue;
        }
        q.init();
        q.push(s);
        comp[s] = c;
        while (!q.empty()) {
            int u = q.pop();
            for (int v = 0; v < g.n; v++) {
                if (g.adj[u][v] && comp[v] == -1) {
                    comp[v] = c;
                    q.push(v);
                }
            }
        }
        c++;
    }
    return c;
}

// Return connected component count
int countComponents(const Graph& g) {
    int tmp[MAXV];
    return countComponents(g, tmp);
}

// Check bipartiteness via BFS
void checkBipartite(const Graph& g, BipResult& r) {
    r.bipartite = true;
    r.cycLen = 0;
    int parent[MAXV], depth[MAXV];
    for (int i = 0; i < g.n; i++) {
        r.color[i] = -1;
        parent[i] = -1;
        depth[i] = 0;
    }
    IntQueue q;

    for (int s = 0; s < g.n; s++) {
        if (r.color[s] != -1) {
            continue;
        }
        r.color[s] = 0;
        q.init();
        q.push(s);
        while (!q.empty()) {
            int u = q.pop();
            for (int v = 0; v < g.n; v++) {
                if (!g.adj[u][v]) {
                    continue;
                }
                if (r.color[v] == -1) {
                    r.color[v] = 1 - r.color[u];
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    q.push(v);
                }
                else if (r.color[v] == r.color[u]) {
                    int a = u, b = v;
                    int left[MAXV], right[MAXV], nl = 0, nr = 0;
                    while (depth[a] > depth[b]) {
                        left[nl++] = a;
                        a = parent[a];
                    }
                    while (depth[b] > depth[a]) {
                        right[nr++] = b;
                        b = parent[b];
                    }
                    while (a != b) {
                        left[nl++] = a;
                        right[nr++] = b;
                        a = parent[a];
                        b = parent[b];
                    }
                    r.cycle[r.cycLen++] = a;
                    for (int i = nl - 1; i >= 0; i--) {
                        r.cycle[r.cycLen++] = left[i];
                    }
                    for (int i = 0; i < nr; i++) {
                        r.cycle[r.cycLen++] = right[i];
                    }
                    r.bipartite = false;
                    return;
                }
            }
        }
    }
}

// Assign two-coloring ignoring conflicts
void looseColouring(const Graph& g, int* col) {
    for (int i = 0; i < g.n; i++) {
        col[i] = -1;
    }
    IntQueue q;
    for (int s = 0; s < g.n; s++) {
        if (col[s] != -1) {
            continue;
        }
        col[s] = 0;
        q.init();
        q.push(s);
        while (!q.empty()) {
            int u = q.pop();
            for (int v = 0; v < g.n; v++) {
                if (g.adj[u][v] && col[v] == -1) {
                    col[v] = 1 - col[u];
                    q.push(v);
                }
            }
        }
    }
}

// Print detected odd cycle
void printCycle(const Graph& g, const BipResult& r) {
    cout << "  Odd cycle preventing bipartiteness: ";
    for (int i = 0; i < r.cycLen; i++) {
        cout << g.name[r.cycle[i]] << " - ";
    }
    cout << g.name[r.cycle[0]] << "   (length " << r.cycLen << ", odd)\n";
}

// Execute Part A workflow
void partA(Graph& g) {
    cout << "\n=========== PART (a): BIPARTITE CHECK ===========\n";
    printSummary(g);
    cout << "\n";
    printMatrix(g, g.adj, "Adjacency matrix:");

    BipResult r;
    checkBipartite(g, r);
    if (r.bipartite) {
        cout << "\nVerdict: YES - the graph is bipartite (every component 2-coloured).\n";
        cout << "The two disjoint vertex sets:\n";
        printSets(g, r.color);
        cout << "No modification needed.\n";
        return;
    }

    cout << "\nVerdict: NO - the graph is NOT bipartite.\n";
    printCycle(g, r);

    int rounds = 0;
    while (!r.bipartite && rounds < 10 && g.n < MAXV) {
        int u = r.cycle[r.cycLen - 1];
        int v = r.cycle[0];
        if (u > v) {
            swapInt(u, v);
        }
        char nn[NAMELEN];
        freshName(g, nn);
        subdivide(g, u, v, nn);
        rounds++;
        cout << "\nModification " << rounds << ": subdivide edge " << g.name[u] << "-" << g.name[v]
             << " with new vertex " << nn
             << "\n  (remove " << g.name[u] << "-" << g.name[v]
             << ", add " << g.name[u] << "-" << nn << " and " << nn << "-" << g.name[v] << ")\n";
        checkBipartite(g, r);
        if (!r.bipartite) {
            cout << "  Re-check: still not bipartite.\n";
            printCycle(g, r);
        }
    }
    if (!r.bipartite && g.n < MAXV) {
        cout << "\nCycle-by-cycle repair did not finish; subdividing every same-colour edge.\n";
        int col[MAXV];
        looseColouring(g, col);
        Edge e[MAXE];
        int m = edgeList(g, e);
        for (int i = 0; i < m; i++) {
            if (col[e[i].u] == col[e[i].v]) {
                char nn[NAMELEN];
                freshName(g, nn);
                if (subdivide(g, e[i].u, e[i].v, nn) == -1) {
                    break;
                }
            }
        }
        checkBipartite(g, r);
    }

    cout << "\n";
    printMatrix(g, g.adj, "Adjacency matrix after modification:");
    printSummary(g);
    cout << "\nRe-verification: the graph is " << (r.bipartite ? "NOW BIPARTITE." : "STILL NOT bipartite.") << "\n";
    if (r.bipartite) {
        cout << "The two disjoint vertex sets:\n";
        printSets(g, r.color);
    }
}

// Backtrack Hamiltonian path search
bool pathDFS(const Graph& g, int* path, int len, bool* vis) {
    if (len == g.n) {
        return true;
    }
    int u = path[len - 1];
    for (int v = 0; v < g.n; v++) {
        if (g.adj[u][v] && !vis[v]) {
            vis[v] = true;
            path[len] = v;
            if (pathDFS(g, path, len + 1, vis)) {
                return true;
            }
            vis[v] = false;
        }
    }
    return false;
}

// Find any Hamiltonian path
bool findPath(const Graph& g, int* out) {
    for (int s = 0; s < g.n; s++) {
        bool vis[MAXV];
        for (int i = 0; i < g.n; i++) {
            vis[i] = false;
        }
        out[0] = s;
        vis[s] = true;
        if (pathDFS(g, out, 1, vis)) {
            return true;
        }
    }
    return false;
}

// Backtrack Hamiltonian circuit search
bool circuitDFS(const Graph& g, int* path, int len, bool* vis) {
    if (len == g.n) {
        return g.adj[path[len - 1]][path[0]] == 1;
    }
    int u = path[len - 1];
    for (int v = 0; v < g.n; v++) {
        if (g.adj[u][v] && !vis[v]) {
            vis[v] = true;
            path[len] = v;
            if (circuitDFS(g, path, len + 1, vis)) {
                return true;
            }
            vis[v] = false;
        }
    }
    return false;
}

// Find any Hamiltonian circuit
bool findCircuit(const Graph& g, int* out) {
    if (g.n < 3) {
        return false;
    }
    bool vis[MAXV];
    for (int i = 0; i < g.n; i++) {
        vis[i] = false;
    }
    out[0] = 0;
    vis[0] = true;
    if (circuitDFS(g, out, 1, vis)) {
        out[g.n] = 0;
        return true;
    }
    return false;
}

// Diagnose missing Hamiltonian circuit
void diagnose(const Graph& g, const BipResult& br) {
    cout << "\nDiagnosis - why there is no Hamiltonian circuit:\n";
    bool any = false;
    int deg[MAXV];
    for (int i = 0; i < g.n; i++) {
        deg[i] = 0;
        for (int j = 0; j < g.n; j++) {
            deg[i] += g.adj[i][j];
        }
    }

    for (int u = 0; u < g.n; u++) {
        if (deg[u] < 2) {
            cout << "  - Vertex " << g.name[u] << " has degree " << deg[u] << " (< 2): it cannot be on a circuit.\n";
            any = true;
        }
    }

    int comps = countComponents(g);
    if (comps > 1) {
        cout << "  - The graph is disconnected (" << comps << " components).\n";
        any = true;
    }
    else {
        Edge e[MAXE];
        int m = edgeList(g, e);
        for (int k = 0; k < m; k++) {
            Graph t = g;
            removeEdge(t, e[k].u, e[k].v);
            if (countComponents(t) > 1) {
                cout << "  - Edge ";
                printEdge(g, e[k].u, e[k].v);
                cout << " is a bridge: a circuit would have to cross it twice, which is impossible.\n";
                any = true;
            }
        }
    }

    if (comps == 1) {
        int c0 = 0, c1 = 0;
        for (int i = 0; i < g.n; i++) {
            if (br.color[i] == 0) {
                c0++;
            }
            else {
                c1++;
            }
        }
        if (c0 != c1) {
            cout << "  - The two vertex sets have sizes " << c0 << " and " << c1
                 << ": a circuit alternates between the sets, so the sizes must be equal.\n";
            any = true;
        }
    }

    int forced[MAXV][MAXV];
    int fdeg[MAXV];
    for (int i = 0; i < g.n; i++) {
        fdeg[i] = 0;
    }
    for (int i = 0; i < g.n; i++) {
        for (int j = 0; j < g.n; j++) {
            forced[i][j] = (g.adj[i][j] && (deg[i] == 2 || deg[j] == 2)) ? 1 : 0;
            if (forced[i][j]) {
                fdeg[i]++;
            }
        }
    }
    for (int u = 0; u < g.n; u++) {
        if (fdeg[u] > 2) {
            cout << "  - Vertex " << g.name[u] << " is forced to use " << fdeg[u] << " edges (more than 2).\n";
            any = true;
        }
    }
    bool seen[MAXV];
    for (int i = 0; i < g.n; i++) {
        seen[i] = false;
    }
    IntQueue q;
    for (int s = 0; s < g.n; s++) {
        if (seen[s] || fdeg[s] != 2) {
            continue;
        }
        int compSize = 0;
        bool allTwo = true;
        q.init();
        q.push(s);
        seen[s] = true;
        while (!q.empty()) {
            int u = q.pop();
            compSize++;
            if (fdeg[u] != 2) {
                allTwo = false;
            }
            for (int v = 0; v < g.n; v++) {
                if (forced[u][v] && !seen[v]) {
                    seen[v] = true;
                    q.push(v);
                }
            }
        }
        if (allTwo && compSize < g.n) {
            cout << "  - Degree-2 vertices force the cycle " << g.name[s];
            int prev = -1, cur = s;
            do {
                int nxt = -1;
                for (int v = 0; v < g.n; v++) {
                    if (forced[cur][v] && v != prev) {
                        nxt = v;
                        break;
                    }
                }
                prev = cur;
                cur = nxt;
                cout << "-" << g.name[cur];
            } while (cur != s);
            cout << " which closes without the other " << g.n - compSize << " vertices.\n";
            any = true;
        }
    }
    if (!any) {
        cout << "  - No simple structural reason detected; exhaustive backtracking found no circuit.\n";
    }
}

// Execute Part B workflow
void partB(Graph& g) {
    cout << "\n=========== PART (b): HAMILTONIAN GRAPH ===========\n";
    BipResult br;
    checkBipartite(g, br);
    if (!br.bipartite) {
        cout << "The current graph is not bipartite. Run option 1 (Part a) first.\n";
        return;
    }
    printSummary(g);
    cout << "\n";
    printMatrix(g, g.adj, "Adjacency matrix:");
    cout << "Bipartite sets:\n";
    printSets(g, br.color);

    int path[MAXV + 1], circ[MAXV + 1];
    bool hasPath = findPath(g, path);
    bool hasCirc = findCircuit(g, circ);

    cout << "\nHamiltonian path   : ";
    if (hasPath) {
        cout << "EXISTS   ";
        printSet(g, path, g.n);
        cout << "\n";
    }
    else {
        cout << "does NOT exist\n";
    }
    cout << "Hamiltonian circuit: ";
    if (hasCirc) {
        cout << "EXISTS   ";
        printSet(g, circ, g.n + 1);
        cout << "\n";
    }
    else {
        cout << "does NOT exist\n";
    }

    if (hasCirc) {
        cout << "\nThe graph already has a Hamiltonian circuit and is bipartite - no modification needed.\n";
        return;
    }

    diagnose(g, br);

    cout << "\nSearching for a bipartite-preserving edge to add...\n";

    int cu[MAXE], cv[MAXE], nc = 0;
    for (int u = g.n - 1; u >= 0; u--) {
        for (int v = u + 1; v < g.n; v++) {
            if (!g.adj[u][v] && br.color[u] != br.color[v]) {
                cu[nc] = u;
                cv[nc] = v;
                nc++;
            }
        }
    }

    int fixU[2], fixV[2], nfix = 0;
    int altU[MAXE], altV[MAXE], nalt = 0;
    int tmp[MAXV + 1];

    for (int i = 0; i < nc; i++) {
        Graph t = g;
        addEdge(t, cu[i], cv[i]);
        if (findCircuit(t, tmp)) {
            if (nfix == 0) {
                fixU[0] = cu[i];
                fixV[0] = cv[i];
                nfix = 1;
            }
            else {
                altU[nalt] = cu[i];
                altV[nalt] = cv[i];
                nalt++;
            }
        }
    }
    for (int i = 0; i < nc && nfix == 0; i++) {
        for (int j = i + 1; j < nc && nfix == 0; j++) {
            Graph t = g;
            addEdge(t, cu[i], cv[i]);
            addEdge(t, cu[j], cv[j]);
            if (findCircuit(t, tmp)) {
                fixU[0] = cu[i];
                fixV[0] = cv[i];
                fixU[1] = cu[j];
                fixV[1] = cv[j];
                nfix = 2;
            }
        }
    }
    if (nfix == 0) {
        cout << "No bipartite-preserving fix with at most 2 edges was found, so no modification is applied.\n";
        return;
    }

    for (int i = 0; i < nfix; i++) {
        addEdge(g, fixU[i], fixV[i]);
        cout << "Modification: add edge ";
        printEdge(g, fixU[i], fixV[i]);
        cout << "  (" << g.name[fixU[i]] << " and " << g.name[fixV[i]]
             << " are in different sets, so the graph stays bipartite)\n";
    }
    if (nalt > 0) {
        cout << "(Other single edges that would also work: ";
        for (int i = 0; i < nalt; i++) {
            printEdge(g, altU[i], altV[i]);
            if (i + 1 < nalt) {
                cout << ", ";
            }
        }
        cout << ")\n";
    }

    cout << "\n";
    printMatrix(g, g.adj, "Adjacency matrix after modification:");
    printSummary(g);

    hasPath = findPath(g, path);
    hasCirc = findCircuit(g, circ);
    BipResult after;
    checkBipartite(g, after);
    cout << "\nRe-check:\n";
    cout << "  Hamiltonian circuit: ";
    if (hasCirc) {
        cout << "EXISTS   ";
        printSet(g, circ, g.n + 1);
        cout << "\n";
    }
    else {
        cout << "does NOT exist\n";
    }
    cout << "  Hamiltonian path   : ";
    if (hasPath) {
        cout << "EXISTS   ";
        printSet(g, path, g.n);
        cout << "\n";
    }
    else {
        cout << "does NOT exist\n";
    }
    cout << "  Still bipartite    : " << (after.bipartite ? "YES" : "NO") << "\n";
    if (after.bipartite) {
        printSets(g, after.color);
    }
}

struct Preset {
    const char* a;
    const char* b;
    int w;
};

const Preset PRESETS[] = {
    {"A", "B", 4}, {"A", "C", 6}, {"B", "D", 5}, {"C", "D", 3}, {"D", "E", 8},
    {"E", "F", 2}, {"F", "G", 7}, {"E", "H", 3}, {"H", "G", 4}, {"F", "C", 9},
    {"S1", "C1", 2}, {"S1", "C2", 4}, {"S2", "C2", 1}, {"S3", "C3", 3}, {"S3", "C4", 5},
    {"S2", "C3", 6}
};
const int NPRESETS = 16;

// Look up preset weight
int findPreset(const char* x, const char* y) {
    for (int i = 0; i < NPRESETS; i++) {
        if ((sequal(PRESETS[i].a, x) && sequal(PRESETS[i].b, y)) ||
            (sequal(PRESETS[i].a, y) && sequal(PRESETS[i].b, x))) {
            return PRESETS[i].w;
        }
    }
    return 0;
}

// Read positive edge weight
int readWeight(const Graph& g, int u, int v) {
    char prompt[96] = "  Weight for edge ";
    int p = slen(prompt);
    scopy(prompt + p, g.name[u]);
    p = slen(prompt);
    prompt[p++] = '-';
    scopy(prompt + p, g.name[v]);
    p = slen(prompt);
    scopy(prompt + p, " (positive integer): ");
    return readInt(prompt, 1, 1000000);
}

// Execute Part C workflow
void partC(Graph& g) {
    cout << "\n=========== PART (c): KRUSKAL'S ALGORITHM ===========\n";
    printSummary(g);
    Edge edges[MAXE];
    int m = edgeList(g, edges);
    if (m == 0) {
        cout << "The graph has no edges - nothing to do.\n";
        return;
    }

    bool canPreset = true;
    for (int i = 0; i < m; i++) {
        if (findPreset(g.name[edges[i].u], g.name[edges[i].v]) == 0) {
            canPreset = false;
        }
    }

    bool usePreset = false;
    if (canPreset) {
        cout << "\nWeights from the project manual are available for this graph.\n";
        usePreset = readInt("  1 = use manual's weights, 2 = enter weights myself: ", 1, 2) == 1;
    }
    static int W[MAXV][MAXV];
    for (int i = 0; i < MAXV; i++) {
        for (int j = 0; j < MAXV; j++) {
            W[i][j] = 0;
        }
    }

    cout << "\nStep 1: assign a positive weight to every edge\n";
    for (int i = 0; i < m; i++) {
        int u = edges[i].u, v = edges[i].v, w;
        if (usePreset) {
            w = findPreset(g.name[u], g.name[v]);
            cout << "  ";
            printEdge(g, u, v);
            cout << " = " << w << "\n";
        }
        else {
            w = readWeight(g, u, v);
        }
        W[u][v] = W[v][u] = w;
    }
    cout << "\n";
    printMatrix(g, W, "Weighted adjacency matrix:");

    cout << "\nStep 2: connectivity check\n";
    int comp[MAXV];
    int comps = countComponents(g, comp);
    if (comps == 1) {
        cout << "  The graph is connected - no edge needs to be added.\n";
    }
    bool added = false;
    while (comps > 1) {
        cout << "  The graph is DISCONNECTED (" << comps << " components): no spanning tree exists yet.\n";
        BipResult br;
        checkBipartite(g, br);
        int deg[MAXV];
        for (int i = 0; i < g.n; i++) {
            deg[i] = 0;
            for (int j = 0; j < g.n; j++) {
                deg[i] += g.adj[i][j];
            }
        }

        int bu = -1, bv = -1, best = 1 << 30;
        for (int pass = 0; pass < 2 && bu == -1; pass++) {
            for (int u = 0; u < g.n; u++) {
                for (int v = u + 1; v < g.n; v++) {
                    if (comp[u] == comp[v]) {
                        continue;
                    }
                    if (pass == 0 && br.bipartite && br.color[u] == br.color[v]) {
                        continue;
                    }
                    if (deg[u] + deg[v] < best) {
                        best = deg[u] + deg[v];
                        bu = u;
                        bv = v;
                    }
                }
            }
        }
        int w = findPreset(g.name[bu], g.name[bv]);
        if (usePreset && w > 0) {
            cout << "  Adding edge ";
            printEdge(g, bu, bv);
            cout << " with weight " << w << " (from the manual).\n";
        }
        else {
            cout << "  Adding edge ";
            printEdge(g, bu, bv);
            cout << " to join two components.\n";
            w = readWeight(g, bu, bv);
        }
        addEdge(g, bu, bv);
        W[bu][bv] = W[bv][bu] = w;
        added = true;
        comps = countComponents(g, comp);
    }
    if (added) {
        cout << "\n";
        printMatrix(g, W, "Weighted adjacency matrix after adding the connecting edge(s):");
        BipResult br;
        checkBipartite(g, br);
        cout << "The graph is now connected and " << (br.bipartite ? "still bipartite." : "not bipartite.") << "\n";
    }

    Edge list[MAXE];
    int cnt = edgeList(g, list);
    for (int i = 0; i < cnt; i++) {
        list[i].w = W[list[i].u][list[i].v];
    }
    for (int i = 1; i < cnt; i++) {
        Edge key = list[i];
        int j = i - 1;
        while (j >= 0 && list[j].w > key.w) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }

    cout << "\nStep 3: edges sorted by weight\n  ";
    for (int i = 0; i < cnt; i++) {
        printEdge(g, list[i].u, list[i].v);
        cout << "(" << list[i].w << ")";
        if (i + 1 < cnt) {
            cout << ", ";
        }
    }
    cout << "\n";

    cout << "\nStep 4: Kruskal's algorithm (Union-Find cycle detection)\n";
    UnionFind uf;
    uf.init(g.n);
    Edge mst[MAXV], rej[MAXE];
    int nm = 0, nr = 0, total = 0, idx = 0;
    for (; idx < cnt && nm < g.n - 1; idx++) {
        Edge e = list[idx];
        int ru = uf.find(e.u), rv = uf.find(e.v);
        cout << "  Edge ";
        printEdge(g, e.u, e.v);
        spaces(5 - edgeLabelLen(g, e.u, e.v));
        cout << " (w=" << e.w << ")  find(" << g.name[e.u] << ")=" << g.name[ru]
             << ", find(" << g.name[e.v] << ")=" << g.name[rv] << "  ->  ";
        if (uf.unite(e.u, e.v)) {
            mst[nm++] = e;
            total += e.w;
            cout << "ACCEPTED (different sets, merged)\n";
        }
        else {
            rej[nr++] = e;
            cout << "REJECTED (same set - would form a cycle)\n";
        }
    }
    if (idx < cnt) {
        cout << "  MST already has " << g.n - 1 << " edges; remaining edges not needed: ";
        for (int i = idx; i < cnt; i++) {
            printEdge(g, list[i].u, list[i].v);
            cout << "(" << list[i].w << ")";
            if (i + 1 < cnt) {
                cout << ", ";
            }
        }
        cout << "\n";
    }

    cout << "\nMinimum Spanning Tree edges (" << nm << "):\n";
    for (int i = 0; i < nm; i++) {
        cout << "  ";
        printEdge(g, mst[i].u, mst[i].v);
        cout << "  (" << mst[i].w << ")\n";
    }
    cout << "Rejected as cycles: ";
    if (nr == 0) {
        cout << "none";
    }
    for (int i = 0; i < nr; i++) {
        printEdge(g, rej[i].u, rej[i].v);
        cout << "(" << rej[i].w << ")";
        if (i + 1 < nr) {
            cout << ", ";
        }
    }
    cout << "\nTotal MST weight = " << total << "\n";
}

// Prompt graph input choice
void chooseGraph(Graph& g) {
    cout << "\nHow do you want to provide the graph?\n"
         << "  1. Enter my own graph (vertices, edges)\n"
         << "  2. Load Test Graph 1 (A..G)\n"
         << "  3. Load Test Graph 2 (students and courses)\n";
    int c = readInt("Choice: ", 1, 3);
    if (c == 2) {
        testGraph1(g);
    }
    else if (c == 3) {
        testGraph2(g);
    }
    else {
        readGraph(g);
    }
}

// Run main program menu
int main() {
    static Graph g;
    try {
        cout << "====================================================\n"
             << "  Discrete Structures Project - Question 2 (Graphs)\n"
             << "====================================================\n";
        chooseGraph(g);
        printSummary(g);
        cout << "\n";
        printMatrix(g, g.adj, "Adjacency matrix:");

        while (true) {
            cout << "\n---------------------- MENU ----------------------\n"
                 << " 1. Check if bipartite; if not, make it bipartite   (Part a)\n"
                 << " 2. Make the bipartite graph Hamiltonian            (Part b)\n"
                 << " 3. Make the graph Kruskal-ready and find its MST   (Part c)\n"
                 << " 4. Show current graph\n"
                 << " 5. Load / enter a different graph\n"
                 << " 0. Exit\n";
            int c = readInt("Choice: ", 0, 5);
            if (c == 1) {
                partA(g);
            }
            else if (c == 2) {
                partB(g);
            }
            else if (c == 3) {
                partC(g);
            }
            else if (c == 4) {
                printSummary(g);
                cout << "\n";
                printMatrix(g, g.adj, "Adjacency matrix:");
            }
            else if (c == 5) {
                chooseGraph(g);
                printSummary(g);
                cout << "\n";
                printMatrix(g, g.adj, "Adjacency matrix:");
            }
            else {
                cout << "Goodbye.\n";
                return 0;
            }
        }
    }
    catch (int) {
        cout << "\n[Input ended - exiting]\n";
    }
    return 0;
}