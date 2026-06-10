
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ─────────────────────────────────────────────
// Nodo del Trie
// ─────────────────────────────────────────────
class TrieNode {
public:
    TrieNode* children[26];
    bool isEndOfWord;

    TrieNode() {
        for (int i = 0; i < 26; i++)
            children[i] = nullptr;
        isEndOfWord = false;
    }
};

class Trie {
private:
    TrieNode* root;

public:
    Trie() {
        root = new TrieNode();
    }

    // Inserta una palabra en el Trie
    void insert(const string& word) {
        TrieNode* current = root;
        for (char ch : word) {
            int idx = ch - 'a';
            if (!current->children[idx])
                current->children[idx] = new TrieNode();
            current = current->children[idx];
        }
        current->isEndOfWord = true;
    }

    /*
     * Busca si existe alguna palabra del diccionario que sea
     * prefijo del string dado desde la posición 'start'.
     *
     * Retorna un vector con las posiciones de fin de cada
     * palabra válida encontrada (exclusivo, estilo [start, end)).
     *
     * Ejemplo: buscarPalabras("applepenapple", 0)
     *          → {5}  porque "apple" termina en índice 5
     */
    vector<int> buscarPalabras(const string& s, int start) {
        vector<int> ends;
        TrieNode* current = root;

        for (int i = start; i < (int)s.size(); i++) {
            int idx = s[i] - 'a';

            if (!current->children[idx])
                break; // No hay más coincidencias posibles

            current = current->children[idx];

            if (current->isEndOfWord)
                ends.push_back(i + 1); // posición siguiente al fin
        }

        return ends;
    }
};

// ─────────────────────────────────────────────
// Segmentación de palabras (Word Break)
//
// Algoritmo: programación dinámica + Trie
//
// dp[i] = true  si s[0..i-1] puede segmentarse con el diccionario
// path[i]       guarda desde qué posición vino la última palabra
//               que terminó en i, para reconstruir el resultado
// ─────────────────────────────────────────────
bool wordBreak(const string& s,
               Trie& trie,
               string& resultado) {

    int n = s.size();

    // dp[i] = true si s[0..i-1] es segmentable
    vector<bool> dp(n + 1, false);
    vector<int>  path(n + 1, -1);

    dp[0] = true; // cadena vacía siempre es válida

    for (int i = 0; i < n; i++) {

        if (!dp[i]) continue; // desde aquí no hay solución parcial

        // Obtenemos todas las palabras del diccionario
        // que empiezan en la posición i
        vector<int> ends = trie.buscarPalabras(s, i);

        for (int end : ends) {
            if (!dp[end]) {
                dp[end]   = true;
                path[end] = i; // la palabra va de i hasta end
            }
        }
    }

    if (!dp[n]) return false;

    // Reconstruir la segmentación siguiendo path hacia atrás
    vector<string> partes;
    int pos = n;

    while (pos > 0) {
        int inicio = path[pos];
        partes.push_back(s.substr(inicio, pos - inicio));
        pos = inicio;
    }

    // Las partes están en orden inverso
    resultado = "";
    for (int i = (int)partes.size() - 1; i >= 0; i--) {
        resultado += partes[i];
        if (i > 0) resultado += " ";
    }

    return true;
}
int main() {

    // Diccionario de palabras válidas
    vector<string> diccionario = {
        "apple", "pen", "pine", "pineapple",
        "cat", "cats", "sand", "and", "dog"
    };

    Trie trie;
    for (const string& w : diccionario)
        trie.insert(w);

    // Casos de prueba
    vector<string> casos = {
        "applepenapple",   // → "apple pen apple"
        "pineapplepen",    // → "pine apple pen" o "pineapple pen"
        "catsanddog",      // → "cats and dog"
        "catsandog",       // → no tiene solución
        "applecat"         // → "apple cat"
    };

    cout << "=== Segmentacion de Palabras con Trie ===\n\n";

    for (const string& s : casos) {
        string resultado;
        bool ok = wordBreak(s, trie, resultado);

        cout << "Cadena   : \"" << s << "\"\n";

        if (ok)
            cout << "Resultado: \"" << resultado << "\"\n";
        else
            cout << "Resultado: No se puede segmentar\n";

        cout << string(40, '-') << "\n";
    }

    return 0;
}