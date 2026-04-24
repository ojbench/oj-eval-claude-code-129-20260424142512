#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <stack>
#include <variant>
#include <set>

using namespace std;

enum class Type {
    INT,
    STRING
};

struct Variable {
    Type type;
    variant<long long, string> value;
};

struct ScopeLayer {
    set<string> declared_names;
};

unordered_map<string, vector<Variable>> var_stacks;
vector<ScopeLayer> scopes;

void print_invalid() {
    cout << "Invalid operation" << endl;
}

bool is_declared_in_current_scope(const string& name) {
    if (scopes.empty()) return false;
    return scopes.back().declared_names.count(name) > 0;
}

Variable* get_variable(const string& name) {
    auto it = var_stacks.find(name);
    if (it == var_stacks.end() || it->second.empty()) {
        return nullptr;
    }
    return &it->second.back();
}

string read_quoted_string() {
    string val;
    char c;
    while (cin.get(c) && c != '"');
    while (cin.get(c)) {
        if (c == '"') break;
        val += c;
    }
    return val;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    scopes.push_back({}); // Global scope

    string cmd;
    while (n--) {
        if (!(cin >> cmd)) break;
        if (cmd == "Indent") {
            scopes.push_back({});
        } else if (cmd == "Dedent") {
            if (scopes.size() <= 1) {
                print_invalid();
                continue;
            }
            for (const string& name : scopes.back().declared_names) {
                var_stacks[name].pop_back();
            }
            scopes.pop_back();
        } else if (cmd == "Declare") {
            string type_str, name;
            cin >> type_str >> name;

            if (type_str == "int") {
                long long val;
                if (!(cin >> val)) {
                    print_invalid();
                } else {
                    if (is_declared_in_current_scope(name)) {
                        print_invalid();
                    } else {
                        var_stacks[name].push_back({Type::INT, val});
                        scopes.back().declared_names.insert(name);
                    }
                }
            } else if (type_str == "string") {
                string val = read_quoted_string();
                if (is_declared_in_current_scope(name)) {
                    print_invalid();
                } else {
                    var_stacks[name].push_back({Type::STRING, val});
                    scopes.back().declared_names.insert(name);
                }
            } else {
                print_invalid();
            }
        } else if (cmd == "Add") {
            string res, v1, v2;
            cin >> res >> v1 >> v2;
            Variable* var_res = get_variable(res);
            Variable* var_v1 = get_variable(v1);
            Variable* var_v2 = get_variable(v2);

            if (!var_res || !var_v1 || !var_v2 || var_res->type != var_v1->type || var_res->type != var_v2->type) {
                print_invalid();
            } else {
                if (var_res->type == Type::INT) {
                    var_res->value = get<long long>(var_v1->value) + get<long long>(var_v2->value);
                } else {
                    var_res->value = get<string>(var_v1->value) + get<string>(var_v2->value);
                }
            }
        } else if (cmd == "SelfAdd") {
            string name;
            cin >> name;

            Variable* var = get_variable(name);
            if (!var) {
                char c;
                while (cin.get(c) && isspace(c));
                if (c == '"') {
                    while (cin.get(c) && c != '"');
                } else {
                    while (cin.peek() != EOF && !isspace(cin.peek())) cin.get(c);
                }
                print_invalid();
            } else {
                if (var->type == Type::INT) {
                    long long val;
                    if (!(cin >> val)) {
                        print_invalid();
                    } else {
                        var->value = get<long long>(var->value) + val;
                    }
                } else {
                    string val = read_quoted_string();
                    var->value = get<string>(var->value) + val;
                }
            }
        } else if (cmd == "Print") {
            string name;
            cin >> name;
            Variable* var = get_variable(name);
            if (!var) {
                print_invalid();
            } else {
                if (var->type == Type::INT) {
                    cout << name << ":" << get<long long>(var->value) << "\n";
                } else {
                    cout << name << ":" << get<string>(var->value) << "\n";
                }
            }
        }
    }

    return 0;
}

