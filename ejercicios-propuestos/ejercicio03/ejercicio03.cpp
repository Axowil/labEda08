
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

// ─────────────────────────────────────────────
// Nodo del Trie con unordered_map
// ─────────────────────────────────────────────
class TrieNode {
public:
    unordered_map<char, TrieNode*> children; // solo hijos existentes
    bool isEndOfWord;

    TrieNode() : isEndOfWord(false) {}

    // Estimación del espacio usado por este nodo
    size_t memoriaBytes() const {
        // Overhead de unordered_map + cada par (char, puntero)
        size_t base = sizeof(TrieNode);
        size_t porHijo = sizeof(char) + sizeof(TrieNode*) + 16; // overhead bucket
        return base + children.size() * porHijo;
    }
};

// ─────────────────────────────────────────────
// Clase Trie con unordered_map
// ─────────────────────────────────────────────
class Trie {
private:
    TrieNode* root;
    int       totalNodos;

    // DFS para contar nodos y memoria
    void contarNodos(TrieNode* node,
                     int& nodos,
                     size_t& bytes) {
        if (!node) return;
        nodos++;
        bytes += node->memoriaBytes();
        for (auto& [ch, hijo] : node->children)
            contarNodos(hijo, nodos, bytes);
    }

    // DFS para listar todas las palabras (display)
    void listar(TrieNode* node,
                string& actual,
                vector<string>& resultado) {
        if (node->isEndOfWord)
            resultado.push_back(actual);
        for (auto& [ch, hijo] : node->children) {
            actual.push_back(ch);
            listar(hijo, actual, resultado);
            actual.pop_back();
        }
    }

    // Función auxiliar recursiva de borrado
    bool borrarAux(TrieNode* node,
                   const string& word,
                   int depth) {
        if (!node) return false;

        if (depth == (int)word.size()) {
            if (!node->isEndOfWord) return false;
            node->isEndOfWord = false;
            return node->children.empty(); // borrar nodo si no tiene hijos
        }

        char ch = word[depth];
        auto it = node->children.find(ch);
        if (it == node->children.end()) return false;

        bool eliminarHijo = borrarAux(it->second, word, depth + 1);

        if (eliminarHijo) {
            delete it->second;
            node->children.erase(it);
            totalNodos--;
            // Este nodo puede borrarse si tampoco tiene más hijos ni es fin
            return node->children.empty() && !node->isEndOfWord;
        }

        return false;
    }

public:
    Trie() : totalNodos(0) {
        root = new TrieNode();
        totalNodos = 1;
    }

    // ── Insertar ──────────────────────────────
    void insert(const string& word) {
        TrieNode* cur = root;
        for (char ch : word) {
            if (cur->children.find(ch) == cur->children.end()) {
                cur->children[ch] = new TrieNode();
                totalNodos++;
            }
            cur = cur->children[ch];
        }
        cur->isEndOfWord = true;
    }

    // ── Buscar ────────────────────────────────
    bool search(const string& word) {
        TrieNode* cur = root;
        for (char ch : word) {
            auto it = cur->children.find(ch);
            if (it == cur->children.end()) return false;
            cur = it->second;
        }
        return cur->isEndOfWord;
    }

    // ── Verificar prefijo ─────────────────────
    bool startsWith(const string& prefix) {
        TrieNode* cur = root;
        for (char ch : prefix) {
            auto it = cur->children.find(ch);
            if (it == cur->children.end()) return false;
            cur = it->second;
        }
        return true;
    }

    // ── Eliminar ──────────────────────────────
    void remove(const string& word) {
        borrarAux(root, word, 0);
    }

    // ── Listar todas las palabras ─────────────
    vector<string> listarTodas() {
        vector<string> resultado;
        string actual = "";
        listar(root, actual, resultado);
        return resultado;
    }

    // ── Estadísticas de memoria ───────────────
    void estadisticas() {
        int nodos = 0;
        size_t bytes = 0;
        contarNodos(root, nodos, bytes);

        // Comparación con arreglo fijo
        size_t bytesArregloFijo = (size_t)nodos * (26 * sizeof(TrieNode*) + sizeof(bool));

        cout << "\n=== Estadisticas de memoria ===\n";
        cout << "Nodos totales          : " << nodos << "\n";
        cout << "Memoria (unordered_map): ~" << bytes << " bytes\n";
        cout << "Memoria (arreglo[26])  : ~" << bytesArregloFijo << " bytes\n";
        cout << "Ahorro aprox.          : "
             << (bytesArregloFijo > bytes ? bytesArregloFijo - bytes : 0)
             << " bytes\n";
    }
};

int main() {

    cout << "=== Trie con unordered_map ===\n\n";

    Trie trie;

    // Palabras de prueba — alfabeto pequeño y disperso
    vector<string> palabras = {
        "the", "a", "there", "answer",
        "any", "by", "bye", "their",
        "hero", "heroplane", "hello", "world"
    };

    for (const string& w : palabras)
        trie.insert(w);

    // Búsquedas
    cout << "Buscar 'the'   : " << (trie.search("the")   ? "Si" : "No") << "\n";
    cout << "Buscar 'hero'  : " << (trie.search("hero")  ? "Si" : "No") << "\n";
    cout << "Buscar 'xyz'   : " << (trie.search("xyz")   ? "Si" : "No") << "\n";
    cout << "Prefijo 'the'  : " << (trie.startsWith("the") ? "Si" : "No") << "\n";
    cout << "Prefijo 'her'  : " << (trie.startsWith("her") ? "Si" : "No") << "\n";

    // Listar todas las palabras
    cout << "\nPalabras insertadas:\n";
    for (const string& w : trie.listarTodas())
        cout << "  " << w << "\n";

    // Eliminar y verificar
    trie.remove("heroplane");
    cout << "\nDespues de eliminar 'heroplane':\n";
    cout << "Buscar 'heroplane': " << (trie.search("heroplane") ? "Si" : "No") << "\n";
    cout << "Buscar 'hero'     : " << (trie.search("hero")      ? "Si" : "No") << "\n";

    // Estadísticas de memoria
    trie.estadisticas();

    cout << "\n=== Conclusion ===\n";
    cout << "unordered_map ahorra memoria cuando el vocabulario\n";
    cout << "es disperso (pocos hijos por nodo) o el alfabeto es\n";
    cout << "grande (ASCII, Unicode). El costo es un overhead de\n";
    cout << "hash en cada acceso, pero generalmente es aceptable.\n";

    return 0;
}