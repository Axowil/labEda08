
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>

using namespace std;

// ─────────────────────────────────────────────
// Nodo del Trie
// ─────────────────────────────────────────────
class TrieNode {
public:
    TrieNode* children[26];
    int       count;      // cuántas palabras terminan aquí (permite duplicados)

    TrieNode() {
        for (int i = 0; i < 26; i++)
            children[i] = nullptr;
        count = 0;
    }
};

// ─────────────────────────────────────────────
// Clase Trie con soporte de ordenamiento
// ─────────────────────────────────────────────
class Trie {
private:
    TrieNode* root;

    /*
     * DFS: recorre hijos de 'a' a 'z' (orden lexicográfico natural).
     * Cuando un nodo tiene count > 0, agrega la palabra formada
     * tantas veces como count indique (manejo de duplicados).
     */
    void dfs(TrieNode* node,
             string& current,
             vector<string>& sorted) {

        if (node->count > 0) {
            for (int k = 0; k < node->count; k++)
                sorted.push_back(current);
        }

        for (int i = 0; i < 26; i++) {
            if (node->children[i]) {
                current.push_back('a' + i);
                dfs(node->children[i], current, sorted);
                current.pop_back();
            }
        }
    }

public:
    Trie() { root = new TrieNode(); }

    // Inserción
    void insert(const string& word) {
        TrieNode* cur = root;
        for (char ch : word) {
            int idx = ch - 'a';
            if (!cur->children[idx])
                cur->children[idx] = new TrieNode();
            cur = cur->children[idx];
        }
        cur->count++;
    }

    // Retorna todas las palabras en orden lexicográfico
    vector<string> sort() {
        vector<string> sorted;
        string current = "";
        dfs(root, current, sorted);
        return sorted;
    }
};

// ─────────────────────────────────────────────
// Comparación de rendimiento
// ─────────────────────────────────────────────
int main() {

    vector<string> palabras = {
        "banana", "apple", "cherry", "date",
        "elderberry", "fig", "grape", "apricot",
        "blueberry", "avocado", "coconut", "durian",
        "apple",    // duplicado intencional
        "grape"     // duplicado intencional
    };

    cout << "=== Ordenamiento con Trie ===\n\n";

    // ── Trie sort ──────────────────────────────
    auto t1 = chrono::high_resolution_clock::now();

    Trie trie;
    for (const string& w : palabras)
        trie.insert(w);

    vector<string> trieOrdenado = trie.sort();

    auto t2 = chrono::high_resolution_clock::now();
    auto durTrie = chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count();

    cout << "Resultado con Trie-sort:\n";
    for (const string& w : trieOrdenado)
        cout << "  " << w << "\n";

    // ── std::sort (quicksort / introsort) ──────
    vector<string> stdOrdenado = palabras;

    auto t3 = chrono::high_resolution_clock::now();

    std::sort(stdOrdenado.begin(), stdOrdenado.end());

    auto t4 = chrono::high_resolution_clock::now();
    auto durStd = chrono::duration_cast<chrono::nanoseconds>(t4 - t3).count();

    cout << "\nResultado con std::sort:\n";
    for (const string& w : stdOrdenado)
        cout << "  " << w << "\n";

    // ── Tiempos ────────────────────────────────
    cout << "\n=== Comparacion de tiempos (nanosegundos) ===\n";
    cout << "Trie-sort : " << durTrie << " ns\n";
    cout << "std::sort : " << durStd  << " ns\n";

    cout << "\n=== Analisis de complejidad ===\n";
    cout << "Trie-sort : O(N*L) insercion + O(N*L) recorrido\n";
    cout << "Quicksort : O(N*L*logN) (cada comparacion cuesta O(L))\n";
    cout << "\nConclusion:\n";
    cout << "  - Trie-sort es asintoticamente mas rapido cuando N es grande.\n";
    cout << "  - Quicksort usa menos memoria (sin nodos extra).\n";
    cout << "  - Para N pequeno, la diferencia practica es minima.\n";

    return 0;
}