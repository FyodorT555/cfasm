#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <set>
using namespace std;
struct token {
    int type, num;
    string str;
    token(int t, int n, string s) {
        type = t, num = n, str = s;
    }
    token(string s) {
        num = 0, str = "";
        if (s == "section") type = 1;
        else if (s == ".data") type = 2;
        else if (s == ".text") type = 3;
        else if (s == "db") type = 4;
        else if (s == "mov") type = 5;
        else if (s == "add") type = 6;
        else if (s == "sub") type = 7;
        else if (s == "and") type = 8;
        else if (s == "or") type = 9;
        else if (s == "xor") type = 10;
        else if (s == "not") type = 11;
        else if (s == "jmp") type = 12;
        else if (s == "jz") type = 13;
        else if (s == "jnz") type = 14;
        else if (s == "js") type = 15;
        else if (s == "jns") type = 16;
        else if (s == "exit") type = 17;
        else if (s == "a") type = 18;
        else if (s == "b") type = 19;
        else if (s == ":") type = 20;
        else if (s == ",") type = 21;
        else if (s == "\n") type = 22;
        else {
            int err = 0, it = 0, tp = 0;
            if (s[0] == '[' && s[(int) s.size() - 1] == ']') {
                it = 1, tp = 1;
                s.pop_back();
            }
            if (s[it] >= '0' && s[it] <= '9') {
                if ((int) s.size() - it != 1 && s[it] == '0' && s[it + 1] == 'b') {
                    it += 2;
                    for (; it < (int) s.size(); it++) {
                        if (s[it] < '0' || s[it] > '1') {
                            err = 1;
                            break;
                        }
                        num = num * 2 + (s[it] - '0');
                        if (num > 255) {
                            err = 1;
                            break;
                        }
                    }
                } else if ((int) s.size() - it != 1 && s[it] == '0' && s[it + 1] == 'x') {
                    it += 2;
                    for (; it < (int) s.size(); it++) {
                        if ((s[it] < '0' || s[it] > '9') && (s[it] < 'a' || s[it] > 'f') && (s[it] < 'A' || s[it] > 'F')) {
                            err = 1;
                            break;
                        }
                        if (s[it] >= '0' && s[it] <= '9') {
                            num = num * 16 + (s[it] - '0');
                        } else if (s[it] >= 'a' && s[it] <= 'f') {
                            num = num * 16 + (s[it] - 'a' + 10);
                        } else {
                            num = num * 16 + (s[it] - 'A' + 10);
                        }
                        if (num > 255) {
                            err = 1;
                            break;
                        }
                    }
                } else {
                    for (; it < (int) s.size(); it++) {
                        if (s[it] < '0' || s[it] > '9') {
                            err = 1;
                            break;
                        }
                        num = num * 10 + (s[it] - '0');
                        if (num > 255) {
                            err = 1;
                            break;
                        }
                    }
                }
                if (!err) {
                    type = 23 + tp;
                } else {
                    type = 0;
                }
            } else {
                for (; it < (int) s.size(); it++) {
                    if ((s[it] < '0' || s[it] > '9') && (s[it] < 'A' || s[it] > 'Z') && (s[it] < 'a' || s[it] > 'z') && s[it] != '_') {
                        err = 1;
                        break;
                    }
                    str += s[it];
                }
                if (!err) {
                    type = 25 + tp;
                } else {
                    type = 0;
                }
            }
        }
    }
};
inline int to_int(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    } else if (c >= 'a' && c <= 'z') {
        return c - 'a' + 26;
    } else if (c >= '0' && c <= '9') {
        return c - '0' + 52;
    } else {
        return (c == '+' ? 62 : 63);
    }
}
inline int g_back(vector<int> &a) {
    int ans = a.back();
    a.pop_back();
    return ans;
}
int main(int argc, char* argv[]) {
    if (argc == 2 && (string) argv[1] == "-v") {
        cout << "cfasm v0.1.0 by ft555" << endl;
        return 0;
    } else if (argc == 2 && (string) argv[1] == "-h") {
        cout << "use: cfasm [input_file] [output_file]" << endl;
        return 0;
    } else if (argc != 3){
        cout << "\e[1;31mError!\e[0m Invalid arguments, use -h for more" << endl;
        return 1;
    }
    int err = 0;
    ifstream in((string) argv[1]);
    if (!in) {
        cout << "\e[1;31mError!\e[0m Can not use the input file" << endl;
        err = 1;
    }
    ofstream out((string) argv[2]);
    if (!out) {
        cout << "\e[1;31mError!\e[0m Can not use the output file" << endl;
        err = 1;
    }
    if (err) return 1;

    // Read input file
    cout << "Reading file..." << endl;
    string s;
    char c;
    int line = 1;
    while (in.get(c)) {
        if (c < 32 && c != 10 || c > 126) {
            cout << "\e[1;31mError!\e[0m Invalid symbol on line " << line << endl;
            err = 1;
        } else {
            s.push_back(c);
            if (c == '\n') line++;
            if ((int) s.size() > (int) 1e5) {
                cout << "\e[1;31mError!\e[0m Max symbols is 1e5" << endl;
                return 1;
            }
        }
    }
    if (err) return 1;

    // Tokenization
    cout << "Tokenization..." << endl;
    vector<vector<token>> tokens(1, vector<token>());
    string t = "";
    for (int i = 0; i < (int) s.size(); i++) {
        if (s[i] == ' ' || s[i] == '\n' || s[i] == '\t' || s[i] == ':' || s[i] == ',' || s[i] == ';') {
            if (t != "") {
                tokens[(int) tokens.size() - 1].push_back(token(t));
                t = "";
                if (!tokens[(int) tokens.size() - 1].back().type) {
                    cout << "\e[1;31mError!\e[0m Invalid token on line " << (int) tokens.size() << endl;
                    err = 1;
                }
            }
            if (s[i] == ',' || s[i] == ':') {
                tokens[(int) tokens.size() - 1].push_back(token(string(1, s[i])));
            } else if (s[i] == '\n') {
                tokens.push_back(vector<token>());
            } else if (s[i] == ';') {
                while (i < (int) s.size() && s[i] != '\n') {
                    i++;
                }
                i--;
            }
        } else {
            t.push_back(s[i]);
        }
    }
    if (err) return 1;

    // Translation...
    cout << "Translation..." << endl;
    err = 1;
    int add = 0;
    for (int i = 0; i < (int) tokens.size(); i++) {
        if ((int) tokens[i].size() == 2 && tokens[i][0].type == 1 && tokens[i][1].type == 3) {
            rotate(tokens.begin(), tokens.begin() + i, tokens.end());
            err = 0;
            add = i;
            break;
        }
    }
    if (err) {
        cout << "\e[1;31mError!\e[0m Section .text was not found" << endl;
        return 1;
    }
    unordered_map<string, int> m;
    int size = 0, type = 0;
    for (int i = 1; i < (int) tokens.size(); i++) {
        if ((int) tokens[i].size() == 2 && tokens[i][0].type == 1 && (tokens[i][1].type == 3 || tokens[i][1].type == 2)) {
            type += (tokens[i][1].type == 2 ? 1 : 2);
            if (type > 1) {
                cout << "\e[1;31mError!\e[0m Invalid command on line " << i + add + 1 << endl;
                return 1;
            }
        } else if (!type && (int) tokens[i].size() && tokens[i][0].type >= 5 && tokens[i][0].type <= 17) {
            size += (((int) tokens[i].size() == 4 && (tokens[i][3].type == 23 || tokens[i][3].type == 24 || tokens[i][1].type == 24 || tokens[i][3].type == 25 || tokens[i][3].type == 26 || tokens[i][1].type == 26) || tokens[i][0].type >= 12 && tokens[i][0].type <= 16) ? 2 : 1);
        } else if (tokens[i].size() == 2 && tokens[i][0].type == 25 && tokens[i][1].type == 20 || tokens[i].size() == 3 && tokens[i][0].type == 25 && tokens[i][1].type == 4 && tokens[i][2].type == 23) {
            if (m.find(tokens[i][0].str) == m.end()) {
                m[tokens[i][0].str] = (!type ? size : size++);
            } else {
                cout << "\e[1;31mError!\e[0m Invalid command on line " << i + add + 1 << endl;
                err = 1;
            }
        }
    }
    if (err) return 1;
    for (int i = 0; i < (int) tokens.size(); i++) {
        if (tokens[i].size() == 4 && tokens[i][0].type == 5 && (tokens[i][3].type == 25 || tokens[i][3].type == 26)) {
            if (m.find(tokens[i][3].str) != m.end()) {
                tokens[i][3].type -= 2;
                tokens[i][3].num = m[tokens[i][3].str];
            }
        } else if (tokens[i].size() == 4 && tokens[i][0].type == 5 && tokens[i][1].type == 26) {
            if (m.find(tokens[i][1].str) != m.end()) {
                tokens[i][1].type -= 2;
                tokens[i][1].num = m[tokens[i][1].str];
            }
        } else if (tokens[i].size() == 2 && tokens[i][0].type >= 12 && tokens[i][0].type <= 16 && tokens[i][1].type == 25) {
            if (m.find(tokens[i][1].str) != m.end()) {
                tokens[i][1].type -= 2;
                tokens[i][1].num = m[tokens[i][1].str];
            }
        }
    }
    vector<unsigned char> bytes(256, 0);
    type = 0;
    int it = 0;
    for (int i = 1; i < (int) tokens.size(); i++) {
        if (tokens[i].size() == 2 && tokens[i][0].type == 1 && tokens[i][1].type == 2) type = 1;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 5 && tokens[i][1].type == 18 && tokens[i][2].type == 21 && tokens[i][3].type == 19) bytes[it++] = 1;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 5 && tokens[i][1].type == 18 && tokens[i][2].type == 21 && tokens[i][3].type == 23) bytes[it++] = 2, bytes[it++] = tokens[i][3].num;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 5 && tokens[i][1].type == 18 && tokens[i][2].type == 21 && tokens[i][3].type == 24) bytes[it++] = 3, bytes[it++] = tokens[i][3].num;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 5 && tokens[i][1].type == 19 && tokens[i][2].type == 21 && tokens[i][3].type == 18) bytes[it++] = 4;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 5 && tokens[i][1].type == 19 && tokens[i][2].type == 21 && tokens[i][3].type == 23) bytes[it++] = 5, bytes[it++] = tokens[i][3].num;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 5 && tokens[i][1].type == 19 && tokens[i][2].type == 21 && tokens[i][3].type == 24) bytes[it++] = 6, bytes[it++] = tokens[i][3].num;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 5 && tokens[i][1].type == 24 && tokens[i][2].type == 21 && tokens[i][3].type == 18) bytes[it++] = 7, bytes[it++] = tokens[i][1].num;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 5 && tokens[i][1].type == 24 && tokens[i][2].type == 21 && tokens[i][3].type == 19) bytes[it++] = 8, bytes[it++] = tokens[i][1].num;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 6 && tokens[i][1].type == 18 && tokens[i][2].type == 21 && tokens[i][3].type == 19) bytes[it++] = 9;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 6 && tokens[i][1].type == 19 && tokens[i][2].type == 21 && tokens[i][3].type == 18) bytes[it++] = 10;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 7 && tokens[i][1].type == 18 && tokens[i][2].type == 21 && tokens[i][3].type == 19) bytes[it++] = 11;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 7 && tokens[i][1].type == 19 && tokens[i][2].type == 21 && tokens[i][3].type == 18) bytes[it++] = 12;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 8 && tokens[i][1].type == 18 && tokens[i][2].type == 21 && tokens[i][3].type == 19) bytes[it++] = 13;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 8 && tokens[i][1].type == 19 && tokens[i][2].type == 21 && tokens[i][3].type == 18) bytes[it++] = 14;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 9 && tokens[i][1].type == 18 && tokens[i][2].type == 21 && tokens[i][3].type == 19) bytes[it++] = 15;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 9 && tokens[i][1].type == 19 && tokens[i][2].type == 21 && tokens[i][3].type == 18) bytes[it++] = 16;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 10 && tokens[i][1].type == 18 && tokens[i][2].type == 21 && tokens[i][3].type == 19) bytes[it++] = 17;
        else if (!type && tokens[i].size() == 4 && tokens[i][0].type == 10 && tokens[i][1].type == 19 && tokens[i][2].type == 21 && tokens[i][3].type == 18) bytes[it++] = 18;
        else if (!type && tokens[i].size() == 2 && tokens[i][0].type == 11 && tokens[i][1].type == 18) bytes[it++] = 19;
        else if (!type && tokens[i].size() == 2 && tokens[i][0].type == 11 && tokens[i][1].type == 19) bytes[it++] = 20;
        else if (!type && tokens[i].size() == 2 && tokens[i][0].type == 12 && tokens[i][1].type == 23) bytes[it++] = 21, bytes[it++] = tokens[i][1].num;
        else if (!type && tokens[i].size() == 2 && tokens[i][0].type == 13 && tokens[i][1].type == 23) bytes[it++] = 22, bytes[it++] = tokens[i][1].num;
        else if (!type && tokens[i].size() == 2 && tokens[i][0].type == 14 && tokens[i][1].type == 23) bytes[it++] = 23, bytes[it++] = tokens[i][1].num;
        else if (!type && tokens[i].size() == 2 && tokens[i][0].type == 15 && tokens[i][1].type == 23) bytes[it++] = 24, bytes[it++] = tokens[i][1].num;
        else if (!type && tokens[i].size() == 2 && tokens[i][0].type == 16 && tokens[i][1].type == 23) bytes[it++] = 25, bytes[it++] = tokens[i][1].num;
        else if (!type && tokens[i].size() == 1 && tokens[i][0].type == 17) bytes[it++] = 0;
        else if (type && tokens[i].size() == 3 && tokens[i][0].type == 25 && tokens[i][1].type == 4 && tokens[i][2].type == 23) bytes[it++] = tokens[i][2].num;
        else if (type && tokens[i].size() == 4 && tokens[i][0].type == 25 && tokens[i][1].type == 20 && tokens[i][2].type == 4 && tokens[i][3].type == 23) bytes[it++] = tokens[i][3].num;
        else if (type || tokens[i].size() != 2 || tokens[i][0].type != 25 || tokens[i][1].type != 20) {
            if (!tokens[i].empty()) {
                if (!type) {
                    cout << "\e[1;31mError!\e[0m Invalid command on line " << i + add + 1 << endl;
                } else {
                    cout << "\e[1;31mError!\e[0m Invalid command on line " << (add ? i - ((int) tokens.size() - add) + 1 : i + 1) << endl;
                }
                err = 1;
            }
        }
    }
    if (err) return 1;
    if (size > 255) {
        cout << "\e[1;31mError!\e[0m Bytes - " << size << "; max - 255" << endl;
        return 1;
    }
    cout << "\e[1;32mSuccessful build!\e[0m" << endl;

    // Create map
    s = "AAAeAAAABAADCRIAAhACIAJwA3EDcgNzA3QDdQN2A3cDeAN5A3oDewN8A30DfgN/AwoOQAFBA1EDAgASAiIAQgATAjMCDQMtA00DDwMvA08DATJQAFIDUwMEAxQBJAM0AUQDBQMVASUDNQFFAwYDFgEmAzYBRgMHAxcBJwM3AUcDCAMYASgDOAFIAwkDGQEpAzkBSQMKAxoBKgM6AUoDCwMbACsDOwBLAxwCPAIdAz0DHgI+Ah8DPwMLBjICAwAjAEMADgMuA04DAAADAAMJDwACEAIgAjACQAJQAmACcAKAApACoAKwAsAC0ALgAvACCicCABICIgAyAkIAUgJiAHICggCSAqIAsgLCANIC4gDyAhMCMwJTAnMCkwKzAtMC8wINAy0DTQNtA40DrQPNA+0DDwMvA08DbwOPA68DzwPvAwsPAwAjAEMAYwCDAKMAwwDjAA4DLgNOA24DjgOuA84D7gMBnwQDFAEkAzQBRANUAWQDdAGEA5QBpAO0AcQD1AHkA/QBBQMVASUDNQFFA1UBZQN1AYUDlQGlA7UBxQPVAeUD9QEGAxYBJgM2AUYDVgFmA3YBhgOWAaYDtgHGA9YB5gP2AQcDFwEnAzcBRwNXAWcDdwGHA5cBpwO3AccD1wHnA/cBCAMYASgDOAFIA1gBaAN4AYgDmAGoA7gByAPYAegD+AEJAxkBKQM5AUkDWQFpA3kBiQOZAakDuQHJA9kB6QP5AQoDGgEqAzoBSgNaAWoDegGKA5oBqgO6AcoD2gHqA/oBCwMbACsDOwBLA1sAawN7AIsDmwCrA7sAywPbAOsD+wAcAjwCXAJ8ApwCvALcAvwCHQM9A10DfQOdA70D3QP9Ax4CPgJeAn4CngK+At4C/gIfAz8DXwN/A58DvwPfA/8DAAACAAMJDwACEAIgAjACQAJQAmACcAKAApACoAKwAsAC0ALgAvACCicCABICIgAyAkIAUgJiAHICggCSAqIAsgLCANIC4gDyAhMCMwJTAnMCkwKzAtMC8wINAy0DTQNtA40DrQPNA+0DDwMvA08DbwOPA68DzwPvAwsPAwAjAEMAYwCDAKMAwwDjAA4DLgNOA24DjgOuA84D7gMBnwQDFAEkAzQBRANUAWQDdAGEA5QBpAO0AcQD1AHkA/QBBQMVASUDNQFFA1UBZQN1AYUDlQGlA7UBxQPVAeUD9QEGAxYBJgM2AUYDVgFmA3YBhgOWAaYDtgHGA9YB5gP2AQcDFwEnAzcBRwNXAWcDdwGHA5cBpwO3AccD1wHnA/cBCAMYASgDOAFIA1gBaAN4AYgDmAGoA7gByAPYAegD+AEJAxkBKQM5AUkDWQFpA3kBiQOZAakDuQHJA9kB6QP5AQoDGgEqAzoBSgNaAWoDegGKA5oBqgO6AcoD2gHqA/oBCwMbACsDOwBLA1sAawN7AIsDmwCrA7sAywPbAOsD+wAcAjwCXAJ8ApwCvALcAvwCHQM9A10DfQOdA70D3QP9Ax4CPgJeAn4CngK+At4C/gIfAz8DXwN/A58DvwPfA/8DAAABAAMJDwACEAIgAjACQAJQAmACcAKAApACoAKwAsAC0ALgAvACCicCABICIgAyAkIAUgJiAHICggCSAqIAsgLCANIC4gDyAhMCMwJTAnMCkwKzAtMC8wINAy0DTQNtA40DrQPNA+0DDwMvA08DbwOPA68DzwPvAwsPAwAjAEMAYwCDAKMAwwDjAA4DLgNOA24DjgOuA84D7gMBnwQDFAEkAzQBRANUAWQDdAGEA5QBpAO0AcQD1AHkA/QBBQMVASUDNQFFA1UBZQN1AYUDlQGlA7UBxQPVAeUD9QEGAxYBJgM2AUYDVgFmA3YBhgOWAaYDtgHGA9YB5gP2AQcDFwEnAzcBRwNXAWcDdwGHA5cBpwO3AccD1wHnA/cBCAMYASgDOAFIA1gBaAN4AYgDmAGoA7gByAPYAegD+AEJAxkBKQM5AUkDWQFpA3kBiQOZAakDuQHJA9kB6QP5AQoDGgEqAzoBSgNaAWoDegGKA5oBqgO6AcoD2gHqA/oBCwMbACsDOwBLA1sAawN7AIsDmwCrA7sAywPbAOsD+wAcAjwCXAJ8ApwCvALcAvwCHQM9A10DfQOdA70D3QP9Ax4CPgJeAn4CngK+At4C/gIfAz8DXwN/A58DvwPfA/8DAAAAAAUJHRACIAIwAkACUAJgAnACgAKQAqACsALAAtAC4ALwAgEDAgMDAwQDBQMGAwcDCAMJAwoDCwMMAw0DDgMPAwojQgFSAmIAcgKCAJICogCyAsIA0gLiAPICcwKTArMC0wLzAkQBRQNGAUcDSAFJA0sDTAFtA40DrQPNA+0DTgFvA48DrwPPA+8DCwlDAoMAowDDAOMAbgOOA64DzgPuAwFoYwJkA3QBhAOUAaQDtAHEA9QB5AP0AWUDdQGFA5UBpQO1AcUD1QHlA/UBZgN2AYYDlgGmA7YBxgPWAeYD9gFnA3cBhwOXAacDtwHHA9cB5wP3AWgDeAGIA5gBqAO4AcgD2AHoA/gBaQN5AYkDmQGpA7kByQPZAekD+QFqA3oBigOaAaoDugHKA9oB6gP6AWsDewCLA5sAqwO7AMsD2wDrA/sAXAJ8ApwCvALcAvwCXQN9A50DvQPdA/0DXgJ+Ap4CvgLeAv4CXwN/A58DvwPfA/8DDABKAQQHLAI8AS0DPQEuAz4BLwM/AQEABAAECw4AAyADQAMCAyIDQgMHAycDRwMJAykDSQMLAysDSwMBLRACMAIRAzEDEgIyAhMDMwMEAyQDRANUARUCNQJVARYDNgNWARcCNwJXARgDOANYARkCOQJZARoDOgNaARsCOwJbARwDPANcAQ0DLQNNA10BHgI+Al4BHwM/A18BCQ9wA3EDcgNzA3QDdQN2A3cDeAN5A3oDewN8A30DfgN/AwoUAQMhA0EDAwMjA0MDBgMmA0YDCAMoA0gDCgMqA0oDDAMsA0wDDwMvA08DDQMUAjQCHQI9AgEAAwADCycAAyADQANgA4ADoAPAA+ADAgMiA0IDYgOCA6IDwgPiAwcDJwNHA2cDhwOnA8cD5wMJAykDSQNpA4kDqQPJA+kDCwMrA0sDawOLA6sDywPrAwF/EAIwAlACcAKQArAC0ALwAhEDMQNRA3EDkQOxA9ED8QMSAjICUgJyApICsgLSAvICEwMzA1MDcwOTA7MD0wPzAwQDJANEA2QDhAOkA8QD5AMVAjUCVQJ1ApUCtQLVAvUCFgM2A1YDdgOWA7YD1gP2AxcCNwJXAncClwK3AtcC9wIYAzgDWAN4A5gDuAPYA/gDGQI5AlkCeQKZArkC2QL5AhoDOgNaA3oDmgO6A9oD+gMbAjsCWwJ7ApsCuwLbAvsCHAM8A1wDfAOcA7wD3AP8Aw0DLQNNA20DjQOtA80D7QMeAj4CXgJ+Ap4CvgLeAv4CHwM/A18DfwOfA78D3wP/Awo3AQMhA0EDYQOBA6EDwQPhAwMDIwNDA2MDgwOjA8MD4wMGAyYDRgNmA4YDpgPGA+YDCAMoA0gDaAOIA6gDyAPoAwoDKgNKA2oDigOqA8oD6gMMAywDTANsA4wDrAPMA+wDDwMvA08DbwOPA68DzwPvAw0PFAI0AlQCdAKUArQC1AL0Ah0CPQJdAn0CnQK9At0C/QIBAAIAAwsnAAMgA0ADYAOAA6ADwAPgAwIDIgNCA2IDggOiA8ID4gMHAycDRwNnA4cDpwPHA+cDCQMpA0kDaQOJA6kDyQPpAwsDKwNLA2sDiwOrA8sD6wMBfxACMAJQAnACkAKwAtAC8AIRAzEDUQNxA5EDsQPRA/EDEgIyAlICcgKSArIC0gLyAhMDMwNTA3MDkwOzA9MD8wMEAyQDRANkA4QDpAPEA+QDFQI1AlUCdQKVArUC1QL1AhYDNgNWA3YDlgO2A9YD9gMXAjcCVwJ3ApcCtwLXAvcCGAM4A1gDeAOYA7gD2AP4AxkCOQJZAnkCmQK5AtkC+QIaAzoDWgN6A5oDugPaA/oDGwI7AlsCewKbArsC2wL7AhwDPANcA3wDnAO8A9wD/AMNAy0DTQNtA40DrQPNA+0DHgI+Al4CfgKeAr4C3gL+Ah8DPwNfA38DnwO/A98D/wMKNwEDIQNBA2EDgQOhA8ED4QMDAyMDQwNjA4MDowPDA+MDBgMmA0YDZgOGA6YDxgPmAwgDKANIA2gDiAOoA8gD6AMKAyoDSgNqA4oDqgPKA+oDDAMsA0wDbAOMA6wDzAPsAw8DLwNPA28DjwOvA88D7wMNDxQCNAJUAnQClAK0AtQC9AIdAj0CXQJ9Ap0CvQLdAv0CAQABAAMLJwADIANAA2ADgAOgA8AD4AMCAyIDQgNiA4IDogPCA+IDBwMnA0cDZwOHA6cDxwPnAwkDKQNJA2kDiQOpA8kD6QMLAysDSwNrA4sDqwPLA+sDAX8QAjACUAJwApACsALQAvACEQMxA1EDcQORA7ED0QPxAxICMgJSAnICkgKyAtIC8gITAzMDUwNzA5MDswPTA/MDBAMkA0QDZAOEA6QDxAPkAxUCNQJVAnUClQK1AtUC9QIWAzYDVgN2A5YDtgPWA/YDFwI3AlcCdwKXArcC1wL3AhgDOANYA3gDmAO4A9gD+AMZAjkCWQJ5ApkCuQLZAvkCGgM6A1oDegOaA7oD2gP6AxsCOwJbAnsCmwK7AtsC+wIcAzwDXAN8A5wDvAPcA/wDDQMtA00DbQONA60DzQPtAx4CPgJeAn4CngK+At4C/gIfAz8DXwN/A58DvwPfA/8DCjcBAyEDQQNhA4EDoQPBA+EDAwMjA0MDYwODA6MDwwPjAwYDJgNGA2YDhgOmA8YD5gMIAygDSANoA4gDqAPIA+gDCgMqA0oDagOKA6oDygPqAwwDLANMA2wDjAOsA8wD7AMPAy8DTwNvA48DrwPPA+8DDQ8UAjQCVAJ0ApQCtALUAvQCHQI9Al0CfQKdAr0C3QL9AgEAAAALCQ8AAwEDAgMDAwQDBQMGAwcDCAMJAwoDCwMMAw0DDgMPAwQVIAMwASEDMQEiAzIBIwMzASQDNAElAyYDJwMoAykDKgMrAywDLQMuAy8DTwEKJ0ABYQOBA6EDwQPhA0IBYwODA6MDwwPjA0UBZgOGA6YDxgPmA0cBaAOIA6gDyAPoA0oBagOKA6oDygPqA2wDjAOsA8wD7ANvA48DrwPPA+8DAWdQAnACkAKwAtAC8AJRA3EDkQOxA9ED8QNSAnICkgKyAtIC8gJTA3MDkwOzA9MD8wNkA4QDpAPEA+QDNQFVAnUClQK1AtUC9QI2AVYDdgOWA7YD1gP2AzcBVwJ3ApcCtwLXAvcCOAFYA3gDmAO4A9gD+AM5AVkCeQKZArkC2QL5AjoBWgN6A5oDugPaA/oDOwFLAVsCewKbArsC2wL7AlwDfAOcA7wD3AP8A20DjQOtA80D7QM+AV4CfgKeAr4C3gL+Aj8BXwN/A58DvwPfA/8DCxhgA4ADoAPAA+ADYgOCA6IDwgPiA2cDhwOnA8cD5wNpA4kDqQPJA+kDawOLA6sDywPrAwcARAENC1QCdAKUArQC1AL0Al0CfQKdAr0C3QL9AgwASQEOADwGEgBMAQUBPQFOARAATQICAAQABAsRAAMgA0ADAgMiA0IDBAMkA0QDCQMpA0kDCwMrA0sDDQMtA00DATEQAjACUAERAzEDUQESAjICUgETAzMDUwEUAjQCVAEVAzUDVQEGAyYDRgNWARcCNwJXARgDOANYARkCOQJZARoDOgNaARsCOwJbARwDPANcAR0CPQJdAR4DPgNeAQ8DLwNPA18BCQ9wA3EDcgNzA3QDdQN2A3cDeAN5A3oDewN8A30DfgN/AwoUAQMhA0EDAwMjA0MDBQMlA0UDCAMoA0gDCgMqA0oDDAMsA0wDDgMuA04DDQMWAjYCHwI/AgIAAwADCy8AAyADQANgA4ADoAPAA+ADAgMiA0IDYgOCA6IDwgPiAwQDJANEA2QDhAOkA8QD5AMJAykDSQNpA4kDqQPJA+kDCwMrA0sDawOLA6sDywPrAw0DLQNNA20DjQOtA80D7QMBfxACMAJQAnACkAKwAtAC8AIRAzEDUQNxA5EDsQPRA/EDEgIyAlICcgKSArIC0gLyAhMDMwNTA3MDkwOzA9MD8wMUAjQCVAJ0ApQCtALUAvQCFQM1A1UDdQOVA7UD1QP1AwYDJgNGA2YDhgOmA8YD5gMXAjcCVwJ3ApcCtwLXAvcCGAM4A1gDeAOYA7gD2AP4AxkCOQJZAnkCmQK5AtkC+QIaAzoDWgN6A5oDugPaA/oDGwI7AlsCewKbArsC2wL7AhwDPANcA3wDnAO8A9wD/AMdAj0CXQJ9Ap0CvQLdAv0CHgM+A14DfgOeA74D3gP+Aw8DLwNPA28DjwOvA88D7wMKNwEDIQNBA2EDgQOhA8ED4QMDAyMDQwNjA4MDowPDA+MDBQMlA0UDZQOFA6UDxQPlAwgDKANIA2gDiAOoA8gD6AMKAyoDSgNqA4oDqgPKA+oDDAMsA0wDbAOMA6wDzAPsAw4DLgNOA24DjgOuA84D7gMNDxYCNgJWAnYClgK2AtYC9gIfAj8CXwJ/Ap8CvwLfAv8CAgACAAMLLwADIANAA2ADgAOgA8AD4AMCAyIDQgNiA4IDogPCA+IDBAMkA0QDZAOEA6QDxAPkAwkDKQNJA2kDiQOpA8kD6QMLAysDSwNrA4sDqwPLA+sDDQMtA00DbQONA60DzQPtAwF/EAIwAlACcAKQArAC0ALwAhEDMQNRA3EDkQOxA9ED8QMSAjICUgJyApICsgLSAvICEwMzA1MDcwOTA7MD0wPzAxQCNAJUAnQClAK0AtQC9AIVAzUDVQN1A5UDtQPVA/UDBgMmA0YDZgOGA6YDxgPmAxcCNwJXAncClwK3AtcC9wIYAzgDWAN4A5gDuAPYA/gDGQI5AlkCeQKZArkC2QL5AhoDOgNaA3oDmgO6A9oD+gMbAjsCWwJ7ApsCuwLbAvsCHAM8A1wDfAOcA7wD3AP8Ax0CPQJdAn0CnQK9At0C/QIeAz4DXgN+A54DvgPeA/4DDwMvA08DbwOPA68DzwPvAwo3AQMhA0EDYQOBA6EDwQPhAwMDIwNDA2MDgwOjA8MD4wMFAyUDRQNlA4UDpQPFA+UDCAMoA0gDaAOIA6gDyAPoAwoDKgNKA2oDigOqA8oD6gMMAywDTANsA4wDrAPMA+wDDgMuA04DbgOOA64DzgPuAw0PFgI2AlYCdgKWArYC1gL2Ah8CPwJfAn8CnwK/At8C/wICAAEAAwsvAAMgA0ADYAOAA6ADwAPgAwIDIgNCA2IDggOiA8ID4gMEAyQDRANkA4QDpAPEA+QDCQMpA0kDaQOJA6kDyQPpAwsDKwNLA2sDiwOrA8sD6wMNAy0DTQNtA40DrQPNA+0DAX8QAjACUAJwApACsALQAvACEQMxA1EDcQORA7ED0QPxAxICMgJSAnICkgKyAtIC8gITAzMDUwNzA5MDswPTA/MDFAI0AlQCdAKUArQC1AL0AhUDNQNVA3UDlQO1A9UD9QMGAyYDRgNmA4YDpgPGA+YDFwI3AlcCdwKXArcC1wL3AhgDOANYA3gDmAO4A9gD+AMZAjkCWQJ5ApkCuQLZAvkCGgM6A1oDegOaA7oD2gP6AxsCOwJbAnsCmwK7AtsC+wIcAzwDXAN8A5wDvAPcA/wDHQI9Al0CfQKdAr0C3QL9Ah4DPgNeA34DngO+A94D/gMPAy8DTwNvA48DrwPPA+8DCjcBAyEDQQNhA4EDoQPBA+EDAwMjA0MDYwODA6MDwwPjAwUDJQNFA2UDhQOlA8UD5QMIAygDSANoA4gDqAPIA+gDCgMqA0oDagOKA6oDygPqAwwDLANMA2wDjAOsA8wD7AMOAy4DTgNuA44DrgPOA+4DDQ8WAjYCVgJ2ApYCtgLWAvYCHwI/Al8CfwKfAr8C3wL/AgIAAAAKCQ8AAwEDAgMDAwQDBQMGAwcDCAMJAwoDCwMMAw0DDgMPAwQUIANAASEDQQEiAyMDJAMlAyYDJwMoA0gBKQNJASoDSgErAywDLQMuAy8DAWswAVACcAKQArAC0ALwAjEBUQNxA5EDsQPRA/EDMgFSAnICkgKyAtIC8gIzAVMDcwOTA7MD0wPzAzQBRAFUAnQClAK0AtQC9AJVA3UDlQO1A9UD9QNmA4YDpgPGA+YDNwFXAncClwK3AtcC9wI4AVgDeAOYA7gD2AP4AzkBWQJ5ApkCuQLZAvkCOgFaA3oDmgO6A9oD+gM7AVsCewKbArsC2wL7AjwBXAN8A5wDvAPcA/wDPQFNAV0CfQKdAr0C3QL9Al4DfgOeA74D3gP+A28DjwOvA88D7wMLHWADgAOgA8AD4ANiA4IDogPCA+IDZAOEA6QDxAPkA2kDiQOpA8kD6QNrA4sDqwPLA+sDbQONA60DzQPtAwokYQOBA6EDwQPhA0MBYwODA6MDwwPjA2UDhQOlA8UD5QNoA4gDqAPIA+gDagOKA6oDygPqA0wBbAOMA6wDzAPsA24DjgOuA84D7gMMAUIBSwEOATUGPgYSAUUBTgEFAjYBRwE/ARABRgJPAg0LVgJ2ApYCtgLWAvYCXwJ/Ap8CvwLfAv8CAwAEAAQBMBACMAJQAREDMQNRARICMgJSARMDMwNTARQCNAJUARUDNQNVARYCNgJWARcDNwNXAQgDKANIA1gBGQI5AlkBGgM6A1oBGwI7AlsBHAM8A1wBHQI9Al0BHgM+A14BHwI/Al8BCQ9wA3EDcgNzA3QDdQN2A3cDeAN5A3oDewN8A30DfgN/AwoUAQMhA0EDAwMjA0MDBQMlA0UDBwMnA0cDCgMqA0oDDAMsA0wDDgMuA04DCxECAyIDQgMEAyQDRAMGAyYDRgMLAysDSwMNAy0DTQMPAy8DTwMNARgCOAIDAAMAAwF/EAIwAlACcAKQArAC0ALwAhEDMQNRA3EDkQOxA9ED8QMSAjICUgJyApICsgLSAvICEwMzA1MDcwOTA7MD0wPzAxQCNAJUAnQClAK0AtQC9AIVAzUDVQN1A5UDtQPVA/UDFgI2AlYCdgKWArYC1gL2AhcDNwNXA3cDlwO3A9cD9wMIAygDSANoA4gDqAPIA+gDGQI5AlkCeQKZArkC2QL5AhoDOgNaA3oDmgO6A9oD+gMbAjsCWwJ7ApsCuwLbAvsCHAM8A1wDfAOcA7wD3AP8Ax0CPQJdAn0CnQK9At0C/QIeAz4DXgN+A54DvgPeA/4DHwI/Al8CfwKfAr8C3wL/Ago3AQMhA0EDYQOBA6EDwQPhAwMDIwNDA2MDgwOjA8MD4wMFAyUDRQNlA4UDpQPFA+UDBwMnA0cDZwOHA6cDxwPnAwoDKgNKA2oDigOqA8oD6gMMAywDTANsA4wDrAPMA+wDDgMuA04DbgOOA64DzgPuAwsvAgMiA0IDYgOCA6IDwgPiAwQDJANEA2QDhAOkA8QD5AMGAyYDRgNmA4YDpgPGA+YDCwMrA0sDawOLA6sDywPrAw0DLQNNA20DjQOtA80D7QMPAy8DTwNvA48DrwPPA+8DDQcYAjgCWAJ4ApgCuALYAvgCAwACAAMBfxACMAJQAnACkAKwAtAC8AIRAzEDUQNxA5EDsQPRA/EDEgIyAlICcgKSArIC0gLyAhMDMwNTA3MDkwOzA9MD8wMUAjQCVAJ0ApQCtALUAvQCFQM1A1UDdQOVA7UD1QP1AxYCNgJWAnYClgK2AtYC9gIXAzcDVwN3A5cDtwPXA/cDCAMoA0gDaAOIA6gDyAPoAxkCOQJZAnkCmQK5AtkC+QIaAzoDWgN6A5oDugPaA/oDGwI7AlsCewKbArsC2wL7AhwDPANcA3wDnAO8A9wD/AMdAj0CXQJ9Ap0CvQLdAv0CHgM+A14DfgOeA74D3gP+Ax8CPwJfAn8CnwK/At8C/wIKNwEDIQNBA2EDgQOhA8ED4QMDAyMDQwNjA4MDowPDA+MDBQMlA0UDZQOFA6UDxQPlAwcDJwNHA2cDhwOnA8cD5wMKAyoDSgNqA4oDqgPKA+oDDAMsA0wDbAOMA6wDzAPsAw4DLgNOA24DjgOuA84D7gMLLwIDIgNCA2IDggOiA8ID4gMEAyQDRANkA4QDpAPEA+QDBgMmA0YDZgOGA6YDxgPmAwsDKwNLA2sDiwOrA8sD6wMNAy0DTQNtA40DrQPNA+0DDwMvA08DbwOPA68DzwPvAw0HGAI4AlgCeAKYArgC2AL4AgMAAQADAX8QAjACUAJwApACsALQAvACEQMxA1EDcQORA7ED0QPxAxICMgJSAnICkgKyAtIC8gITAzMDUwNzA5MDswPTA/MDFAI0AlQCdAKUArQC1AL0AhUDNQNVA3UDlQO1A9UD9QMWAjYCVgJ2ApYCtgLWAvYCFwM3A1cDdwOXA7cD1wP3AwgDKANIA2gDiAOoA8gD6AMZAjkCWQJ5ApkCuQLZAvkCGgM6A1oDegOaA7oD2gP6AxsCOwJbAnsCmwK7AtsC+wIcAzwDXAN8A5wDvAPcA/wDHQI9Al0CfQKdAr0C3QL9Ah4DPgNeA34DngO+A94D/gMfAj8CXwJ/Ap8CvwLfAv8CCjcBAyEDQQNhA4EDoQPBA+EDAwMjA0MDYwODA6MDwwPjAwUDJQNFA2UDhQOlA8UD5QMHAycDRwNnA4cDpwPHA+cDCgMqA0oDagOKA6oDygPqAwwDLANMA2wDjAOsA8wD7AMOAy4DTgNuA44DrgPOA+4DCy8CAyIDQgNiA4IDogPCA+IDBAMkA0QDZAOEA6QDxAPkAwYDJgNGA2YDhgOmA8YD5gMLAysDSwNrA4sDqwPLA+sDDQMtA00DbQONA60DzQPtAw8DLwNPA28DjwOvA88D7wMNBxgCOAJYAngCmAK4AtgC+AIDAAAACgkPAAMBAwIDAwMEAwUDBgMHAwgDCQMKAwsDDAMNAw4DDwMEFSADIQNBASIDQgEjA0MBJAMlAyYDJwMoAykDKgNKASsDSwEsA0wBLQMuAy8DAW4wAVACcAKQArAC0ALwAjEBUQNxA5EDsQPRA/EDMgFSAnICkgKyAtIC8gIzAVMDcwOTA7MD0wPzAzQBVAJ0ApQCtALUAvQCNQFVA3UDlQO1A9UD9QM2AUYBVgJ2ApYCtgLWAvYCVwN3A5cDtwPXA/cDaAOIA6gDyAPoAzkBWQJ5ApkCuQLZAvkCOgFaA3oDmgO6A9oD+gM7AVsCewKbArsC2wL7AjwBXAN8A5wDvAPcA/wDPQFdAn0CnQK9At0C/QI+AV4DfgOeA74D3gP+Az8BTwFfAn8CnwK/At8C/wIFAkABOAFJAQokYQOBA6EDwQPhA2MDgwOjA8MD4wNFAWUDhQOlA8UD5QNnA4cDpwPHA+cDagOKA6oDygPqA2wDjAOsA8wD7ANOAW4DjgOuA84D7gMLHWIDggOiA8ID4gNkA4QDpAPEA+QDZgOGA6YDxgPmA2sDiwOrA8sD6wNtA40DrQPNA+0DbwOPA68DzwPvAwwBRAFNAQ4ANwYSAEcBEABIAg0FWAJ4ApgCuALYAvgCBAAEAAQKFAADIANAAwMDIwNDAwUDJQNFAwcDJwNHAwkDKQNJAwwDLANMAw4DLgNOAwExEAMwA1ABAQMhA0EDUQESAjICUgETAzMDUwEUAjQCVAEVAzUDVQEWAjYCVgEXAzcDVwEYAjgCWAEZAzkDWQEKAyoDSgNaARsCOwJbARwDPANcAR0CPQJdAR4DPgNeAR8CPwJfAQkPcANxA3IDcwN0AXUBdgF3AXgBeQF6AXsBfAF9AX4BfwENAxECMQIaAjoCCw4EAyQDRAMGAyYDRgMIAygDSAMNAy0DTQMPAy8DTwMEAAMAAwo3AAMgA0ADYAOAA6ADwAPgAwMDIwNDA2MDgwOjA8MD4wMFAyUDRQNlA4UDpQPFA+UDBwMnA0cDZwOHA6cDxwPnAwkDKQNJA2kDiQOpA8kD6QMMAywDTANsA4wDrAPMA+wDDgMuA04DbgOOA64DzgPuAwF/EAMwA1ADcAOQA7AD0APwAwEDIQNBA2EDgQOhA8ED4QMSAjICUgJyApICsgLSAvICEwMzA1MDcwOTA7MD0wPzAxQCNAJUAnQClAK0AtQC9AIVAzUDVQN1A5UDtQPVA/UDFgI2AlYCdgKWArYC1gL2AhcDNwNXA3cDlwO3A9cD9wMYAjgCWAJ4ApgCuALYAvgCGQM5A1kDeQOZA7kD2QP5AwoDKgNKA2oDigOqA8oD6gMbAjsCWwJ7ApsCuwLbAvsCHAM8A1wDfAOcA7wD3AP8Ax0CPQJdAn0CnQK9At0C/QIeAz4DXgN+A54DvgPeA/4DHwI/Al8CfwKfAr8C3wL/Ag0PEQIxAlECcQKRArEC0QLxAhoCOgJaAnoCmgK6AtoC+gILJwQDJANEA2QDhAOkA8QD5AMGAyYDRgNmA4YDpgPGA+YDCAMoA0gDaAOIA6gDyAPoAw0DLQNNA20DjQOtA80D7QMPAy8DTwNvA48DrwPPA+8DBAACAAMKNwADIANAA2ADgAOgA8AD4AMDAyMDQwNjA4MDowPDA+MDBQMlA0UDZQOFA6UDxQPlAwcDJwNHA2cDhwOnA8cD5wMJAykDSQNpA4kDqQPJA+kDDAMsA0wDbAOMA6wDzAPsAw4DLgNOA24DjgOuA84D7gMBfxADMANQA3ADkAOwA9AD8AMBAyEDQQNhA4EDoQPBA+EDEgIyAlICcgKSArIC0gLyAhMDMwNTA3MDkwOzA9MD8wMUAjQCVAJ0ApQCtALUAvQCFQM1A1UDdQOVA7UD1QP1AxYCNgJWAnYClgK2AtYC9gIXAzcDVwN3A5cDtwPXA/cDGAI4AlgCeAKYArgC2AL4AhkDOQNZA3kDmQO5A9kD+QMKAyoDSgNqA4oDqgPKA+oDGwI7AlsCewKbArsC2wL7AhwDPANcA3wDnAO8A9wD/AMdAj0CXQJ9Ap0CvQLdAv0CHgM+A14DfgOeA74D3gP+Ax8CPwJfAn8CnwK/At8C/wINDxECMQJRAnECkQKxAtEC8QIaAjoCWgJ6ApoCugLaAvoCCycEAyQDRANkA4QDpAPEA+QDBgMmA0YDZgOGA6YDxgPmAwgDKANIA2gDiAOoA8gD6AMNAy0DTQNtA40DrQPNA+0DDwMvA08DbwOPA68DzwPvAwQAAQADCjcAAyADQANgA4ADoAPAA+ADAwMjA0MDYwODA6MDwwPjAwUDJQNFA2UDhQOlA8UD5QMHAycDRwNnA4cDpwPHA+cDCQMpA0kDaQOJA6kDyQPpAwwDLANMA2wDjAOsA8wD7AMOAy4DTgNuA44DrgPOA+4DAX8QAzADUANwA5ADsAPQA/ADAQMhA0EDYQOBA6EDwQPhAxICMgJSAnICkgKyAtIC8gITAzMDUwNzA5MDswPTA/MDFAI0AlQCdAKUArQC1AL0AhUDNQNVA3UDlQO1A9UD9QMWAjYCVgJ2ApYCtgLWAvYCFwM3A1cDdwOXA7cD1wP3AxgCOAJYAngCmAK4AtgC+AIZAzkDWQN5A5kDuQPZA/kDCgMqA0oDagOKA6oDygPqAxsCOwJbAnsCmwK7AtsC+wIcAzwDXAN8A5wDvAPcA/wDHQI9Al0CfQKdAr0C3QL9Ah4DPgNeA34DngO+A94D/gMfAj8CXwJ/Ap8CvwLfAv8CDQ8RAjECUQJxApECsQLRAvECGgI6AloCegKaAroC2gL6AgsnBAMkA0QDZAOEA6QDxAPkAwYDJgNGA2YDhgOmA8YD5gMIAygDSANoA4gDqAPIA+gDDQMtA00DbQONA60DzQPtAw8DLwNPA28DjwOvA88D7wMEAAAACgkPAAMBAwIDAwMEAwUDBgMHAwgDCQMKAwsDDAMNAw4DDwMEFSADIQMiAyMDQwEkA0QBJQNFASYDJwMoAykDKgMrAywDTAEtA00BLgNOAS8DDgEwBjkGEgFAAUkBAWpQA3ADkAOwA9AD8ANhA4EDoQPBA+EDMgFSAnICkgKyAtIC8gIzAVMDcwOTA7MD0wPzAzQBVAJ0ApQCtALUAvQCNQFVA3UDlQO1A9UD9QM2AVYCdgKWArYC1gL2AjcBVwN3A5cDtwPXA/cDOAFIAVgCeAKYArgC2AL4AlkDeQOZA7kD2QP5A2oDigOqA8oD6gM7AVsCewKbArsC2wL7AjwBXAN8A5wDvAPcA/wDPQFdAn0CnQK9At0C/QI+AV4DfgOeA74D3gP+Az8BXwJ/Ap8CvwLfAv8CCiNgA4ADoAPAA+ADYwODA6MDwwPjA2UDhQOlA8UD5QNHAWcDhwOnA8cD5wNpA4kDqQPJA+kDbAOMA6wDzAPsA24DjgOuA84D7gMFAzEBQgE6AUsBEAFBAkoCDQtRAnECkQKxAtEC8QJaAnoCmgK6AtoC+gILGGQDhAOkA8QD5ANmA4YDpgPGA+YDaAOIA6gDyAPoA20DjQOtA80D7QNvA48DrwPPA+8DDAFGAU8BBQAEAAUKBQADIANAAwIDIgNCAwEKEAMwA1ABEQIxAlEBEgMyA1IBMwNTAQkNcAFxAXIBcwF0AXUBdgEHAhcCJwI3AkcCVwJnAgsFAQMhA0EDAwAjAEMADQATAgQLBAMUASQDNAFEA1QBBQMVACUDNQBFA1UABQADAAUKDwADIANAA2ADgAOgA8AD4AMCAyIDQgNiA4IDogPCA+IDARcQAzADUANwA5ADsAPQA/ADEQIxAlECcQKRArEC0QLxAhIDMgNSA3IDkgOyA9ID8gMLDwEDIQNBA2EDgQOhA8ED4QMDACMAQwBjAIMAowDDAOMADQcTAjMCUwJzApMCswLTAvMCBB8EAxQBJAM0AUQDVAFkA3QBhAOUAaQDtAHEA9QB5AP0AQUDFQAlAzUARQNVAGUDdQCFA5UApQO1AMUD1QDlA/UACQ8HAhcCJwI3AkcCVwJnAncChwKXAqcCtwLHAtcC5wL3AgUAAgAFCg8AAyADQANgA4ADoAPAA+ADAgMiA0IDYgOCA6IDwgPiAwEXEAMwA1ADcAOQA7AD0APwAxECMQJRAnECkQKxAtEC8QISAzIDUgNyA5IDsgPSA/IDCw8BAyEDQQNhA4EDoQPBA+EDAwAjAEMAYwCDAKMAwwDjAA0HEwIzAlMCcwKTArMC0wLzAgQfBAMUASQDNAFEA1QBZAN0AYQDlAGkA7QBxAPUAeQD9AEFAxUAJQM1AEUDVQBlA3UAhQOVAKUDtQDFA9UA5QP1AAkPBwIXAicCNwJHAlcCZwJ3AocClwKnArcCxwLXAucC9wIFAAEABQoPAAMgA0ADYAOAA6ADwAPgAwIDIgNCA2IDggOiA8ID4gMBFxADMANQA3ADkAOwA9AD8AMRAjECUQJxApECsQLRAvECEgMyA1IDcgOSA7ID0gPyAwsPAQMhA0EDYQOBA6EDwQPhAwMAIwBDAGMAgwCjAMMA4wANBxMCMwJTAnMCkwKzAtMC8wIEHwQDFAEkAzQBRANUAWQDdAGEA5QBpAO0AcQD1AHkA/QBBQMVACUDNQBFA1UAZQN1AIUDlQClA7UAxQPVAOUD9QAJDwcAFwAnADcARwJXAmcCdwKHApcCpwK3AscC1wLnAvcCBQAAAAgJFQADAQMCAwMDBAMFAwYDFwAnADcARwBXAGcAdwCHAJcApwC3AMcA1wDnAPcABB8gAyEDIgMjAyQDNAFEAFQBZAN0AYQDlAGkA7QBxAPUAeQD9AElAzUARQNVAGUDdQCFA5UApQO1AMUD1QDlA/UAARQwAVADcAOQA7AD0APwAzEBQQFRAnECkQKxAtEC8QJSA3IDkgOyA9ID8gMKCkABYAOAA6ADwAPgA2IDggOiA8ID4gMLCWEDgQOhA8ED4QNjAIMAowDDAOMADgAyBhIAQgEQAEMCDQVTAnMCkwKzAtMC8wI=";
    vector<int> num;
    for (int i = 0; i < s.size(); i += 4) {
        num.push_back((to_int(s[i]) << 2) | (to_int(s[i + 1]) >> 4));
        if (s[i + 2] == '=') break;
        num.push_back(((to_int(s[i + 1]) & 15) << 4) | (to_int(s[i + 2]) >> 2));
        if (s[i + 3] == '=') break;
        num.push_back(((to_int(s[i + 2]) & 3) << 6) | to_int(s[i + 3]));
    }
    reverse(num.begin(), num.end());
    num.pop_back();
    num.pop_back();
    int c_size = g_back(num) | (g_back(num) << 8);
    vector<vector<vector<vector<pair<int, int>>>>> l_map(5, vector<vector<vector<pair<int, int>>>>(6, vector<vector<pair<int, int>>>(16, vector<pair<int, int>>(16, {0, 0}))));
    for (int i = 0; i < c_size; i++) {
        int x = g_back(num) | (g_back(num) << 8);
        int y = g_back(num) | (g_back(num) << 8);
        int cnt = g_back(num);
        for (int j = 0; j <= cnt; j++) {
            int l_type = g_back(num);
            int cnt_l = g_back(num);
            for (int k = 0; k <= cnt_l; k++) {
                int pos = g_back(num);
                int rot = g_back(num);
                l_map[y][x][pos >> 4][pos & 15] = { l_type, rot };
            }
        }
    }

    it = 0;
    for (int i = 19; i < 83; i += 9) {
        for (int j = 5; j < 68; j += 2) {
            for (int k = 0; k < 8; k++) {
                if (bytes[it] & (1 << k)) {
                    if (k % 2 == 0) {
                        l_map[j / 16][(i - k) / 16][j % 16][(i - k) % 16] = {7, 2};
                    } else {
                        l_map[j / 16][(i - k) / 16][j % 16][(i - k) % 16] = {14, 6};
                    }
                }
            }
            it++;
        }
    }

    vector<int> a_num;
    a_num.push_back(0);
    a_num.push_back(0);
    a_num.push_back(30);
    a_num.push_back(0);
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 6; j++) {
            a_num.push_back(j);
            a_num.push_back(0);
            a_num.push_back(i);
            a_num.push_back(0);
            set<int> st;
            for (int x = 0; x < 16; x++) {
                for (int y = 0; y < 16; y++) {
                    if (l_map[i][j][x][y].first) st.insert(l_map[i][j][x][y].first);
                }
            }
            a_num.push_back(st.size() - 1);
            for (int l_type : st) {
                a_num.push_back(l_type);
                int l_cnt = 0;
                for (int x = 0; x < 16; x++) {
                    for (int y = 0; y < 16; y++) {
                        if (l_map[i][j][x][y].first == l_type) {
                            l_cnt++;
                        }
                    }
                }
                a_num.push_back(l_cnt - 1);
                for (int x = 0; x < 16; x++) {
                    for (int y = 0; y < 16; y++) {
                        if (l_map[i][j][x][y].first == l_type) {
                            a_num.push_back((x << 4) | y);
                            a_num.push_back(l_map[i][j][x][y].second);
                        }
                    }
                }
            }
        }
    }
    string l_ans = "";
    int cnt_t = 0;
    while (a_num.size() % 3) {
        a_num.push_back(0);
        cnt_t++;
    }
    string g = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    for (int i = 0; i < a_num.size(); i += 3) {
        l_ans.push_back(g[a_num[i] >> 2]);
        l_ans.push_back(g[((a_num[i] & 3) << 4) | (a_num[i + 1] >> 4)]);
        l_ans.push_back(g[((a_num[i + 1] & 15) << 2) | (a_num[i + 2] >> 6)]);
        l_ans.push_back(g[a_num[i + 2] & 0b111111]);
    }
    for (int i = 0; i < cnt_t; i++) {
        l_ans.pop_back();
    }
    for (int i = 0; i < cnt_t; i++) {
        l_ans.push_back('=');
    }
    out << l_ans;
    cout << "Bytes: " << size << endl;

    return 0;
}
