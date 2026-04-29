#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

class Database {
private:
    string filename;
    json tables;

public:
    Database(string file) {
        filename = file;

        ifstream in(filename);

        if (in.good()) {
            load();
        } else {
            tables = json::object();
            save();
        }
    }

    void save() {
        ofstream file(filename);
        file << tables.dump(4);
    }

    void load() {
        ifstream file(filename);
        file >> tables;
    }

    void show_tables() {
        cout << "\nTables in current database:\n";

        if (tables.empty()) {
            cout << "No tables found\n";
            return;
        }

        for (auto& table : tables.items()) {
            cout << table.key() << "\n";
        }
    }

    void create_table(string table_name, vector<string> columns) {
        if (tables.contains(table_name)) {
            cout << "Table already exists\n";
            return;
        }

        tables[table_name]["columns"] = columns;
        tables[table_name]["rows"] = json::array();

        save();
        cout << "Table '" << table_name << "' created\n";
    }

    void insert_row(string table_name, vector<json> values) {
        if (!tables.contains(table_name)) {
            cout << "Table does not exist\n";
            return;
        }

        if (values.size() != tables[table_name]["columns"].size()) {
            cout << "Column count does not match values\n";
            return;
        }

        tables[table_name]["rows"].push_back(values);
        save();

        cout << "Row inserted into '" << table_name << "'\n";
    }

    void select_all(string table_name) {
        if (!tables.contains(table_name)) {
            cout << "Table does not exist\n";
            return;
        }

        cout << "\nTABLE: " << table_name << "\n";

        for (auto col : tables[table_name]["columns"]) {
            cout << col << "\t";
        }

        cout << "\n";

        for (auto row : tables[table_name]["rows"]) {
            for (auto value : row) {
                cout << value << "\t";
            }
            cout << "\n";
        }
    }

    int get_column_index(string table_name, string column) {
        auto columns = tables[table_name]["columns"];

        for (int i = 0; i < columns.size(); i++) {
            if (columns[i] == column) {
                return i;
            }
        }

        return -1;
    }

    bool compare(json cell_value, string op, int value) {
        if (!cell_value.is_number_integer()) {
            return false;
        }

        int cell = cell_value.get<int>();

        if (op == ">") return cell > value;
        if (op == "<") return cell < value;
        if (op == "==") return cell == value;

        return false;
    }

    void select_where(string table_name, string column, string op, int value) {
        if (!tables.contains(table_name)) {
            cout << "Table does not exist\n";
            return;
        }

        int col_index = get_column_index(table_name, column);

        if (col_index == -1) {
            cout << "Column does not exist\n";
            return;
        }

        cout << "\nFILTERED RESULTS FROM " << table_name << "\n";

        for (auto row : tables[table_name]["rows"]) {
            if (compare(row[col_index], op, value)) {
                for (auto value : row) {
                    cout << value << "\t";
                }
                cout << "\n";
            }
        }
    }

    void delete_where(string table_name, string column, string op, int value) {
        if (!tables.contains(table_name)) {
            cout << "Table does not exist\n";
            return;
        }

        int col_index = get_column_index(table_name, column);

        if (col_index == -1) {
            cout << "Column does not exist\n";
            return;
        }

        json new_rows = json::array();
        int original_count = tables[table_name]["rows"].size();

        for (auto row : tables[table_name]["rows"]) {
            if (!compare(row[col_index], op, value)) {
                new_rows.push_back(row);
            }
        }

        tables[table_name]["rows"] = new_rows;
        save();

        int deleted_count = original_count - new_rows.size();

        cout << "Deleted " << deleted_count << " row(s) from '" << table_name << "'\n";
    }

    void update_where(
        string table_name,
        string set_column,
        int new_value,
        string where_column,
        string op,
        int where_value
    ) {
        if (!tables.contains(table_name)) {
            cout << "Table does not exist\n";
            return;
        }

        int set_index = get_column_index(table_name, set_column);
        int where_index = get_column_index(table_name, where_column);

        if (set_index == -1 || where_index == -1) {
            cout << "Column does not exist\n";
            return;
        }

        int updated_count = 0;

        for (auto& row : tables[table_name]["rows"]) {
            if (compare(row[where_index], op, where_value)) {
                row[set_index] = new_value;
                updated_count++;
            }
        }

        save();

        cout << "Updated " << updated_count << " row(s) in '" << table_name << "'\n";
    }
};

bool is_number(string s) {
    if (s.empty()) return false;

    for (char c : s) {
        if (!isdigit(c)) return false;
    }

    return true;
}

vector<string> split(string command) {
    vector<string> parts;
    stringstream ss(command);
    string word;

    while (ss >> word) {
        parts.push_back(word);
    }

    return parts;
}

string to_uppercase(string text) {
    for (char& c : text) {
        c = toupper(c);
    }

    return text;
}

int main() {
    Database db("mydb.json");

    cout << "Database Started\n";
    cout << "Type HELP to see commands, EXIT to quit\n\n";

    while (true) {
        string command;

        cout << "DB> ";
        getline(cin, command);

        if (command.empty()) {
            continue;
        }

        vector<string> parts = split(command);

        if (parts.empty()) {
            continue;
        }

        string first = to_uppercase(parts[0]);

        if (first == "EXIT") {
            cout << "Exiting database\n";
            break;
        }

        else if (first == "HELP") {
            cout << R"(
Commands:

SHOW TABLES

CREATE students id name marks

INSERT students 1 Aryan 58

SELECT students
SELECT students marks > 80

UPDATE students marks = 98 WHERE id == 1

DELETE students id == 2

EXIT
)";
        }

        else if (first == "SHOW") {
            if (parts.size() == 2 && to_uppercase(parts[1]) == "TABLES") {
                db.show_tables();
            } else {
                cout << "Invalid SHOW command\n";
            }
        }

        else if (first == "CREATE") {
            if (parts.size() < 3) {
                cout << "Invalid CREATE command\n";
                continue;
            }

            string table = parts[1];
            vector<string> columns(parts.begin() + 2, parts.end());

            db.create_table(table, columns);
        }

        else if (first == "INSERT") {
            if (parts.size() < 3) {
                cout << "Invalid INSERT command\n";
                continue;
            }

            string table = parts[1];
            vector<json> values;

            for (int i = 2; i < parts.size(); i++) {
                if (is_number(parts[i])) {
                    values.push_back(stoi(parts[i]));
                } else {
                    values.push_back(parts[i]);
                }
            }

            db.insert_row(table, values);
        }

        else if (first == "SELECT") {
            if (parts.size() == 2) {
                db.select_all(parts[1]);
            }

            else if (parts.size() == 5) {
                string table = parts[1];
                string column = parts[2];
                string op = parts[3];
                int value = stoi(parts[4]);

                db.select_where(table, column, op, value);
            }

            else {
                cout << "Invalid SELECT command\n";
            }
        }

        else if (first == "DELETE") {
            if (parts.size() != 5) {
                cout << "Invalid DELETE command\n";
                continue;
            }

            string table = parts[1];
            string column = parts[2];
            string op = parts[3];
            int value = stoi(parts[4]);

            db.delete_where(table, column, op, value);
        }

        else if (first == "UPDATE") {
            if (parts.size() != 9) {
                cout << "Invalid UPDATE command\n";
                continue;
            }

            string table = parts[1];
            string set_column = parts[2];
            int new_value = stoi(parts[4]);

            string where_keyword = to_uppercase(parts[5]);

            if (where_keyword != "WHERE") {
                cout << "Invalid UPDATE command. Missing WHERE\n";
                continue;
            }

            string where_column = parts[6];
            string op = parts[7];
            int where_value = stoi(parts[8]);

            db.update_where(
                table,
                set_column,
                new_value,
                where_column,
                op,
                where_value
            );
        }

        else {
            cout << "Unknown command. Type HELP.\n";
        }
    }

    return 0;
}