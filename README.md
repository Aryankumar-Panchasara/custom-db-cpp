# 💾 Custom File-Based Database Management System (C++)

A lightweight **command-line database engine** built in C++ that supports SQL-like operations such as table creation, insertion, querying, updating, and deletion — with persistent storage using JSON.

---

## ⚡ Key Features

- 🧱 Create tables with custom schema  
- ➕ Insert records (supports integers & strings)  
- 🔍 Query data (SELECT with conditions)  
- ✏️ Update records using conditions  
- 🗑️ Delete records using conditions  
- 💾 Persistent storage using JSON files  
- 📂 View all tables in database (`SHOW TABLES`)  
- 🖥️ Interactive CLI interface  

---

## 📌 Project Overview

This project simulates a **mini DBMS (Database Management System)** where:

User Commands (CLI) → Command Parser → Database Engine → JSON Storage (`mydb.json`)

---

## 📂 File Structure

custom-db-cpp/  
├── main.cpp          # Main CLI + command parser  
├── json.hpp          # JSON library (nlohmann)  
├── mydb.json         # Database storage file (auto-created)  
└── README.md  

---

## 🧠 How It Works

### Database Storage

All data is stored in a JSON file:

{
  "students": {
    "columns": ["id", "name", "marks"],
    "rows": [
      [1, "Akp", 85],
      [2, "Aryan", 92]
    ]
  }
}

### Table Structure

Each table contains:
- columns → schema definition  
- rows → actual data  

### Command Flow

Example:

INSERT students 1 Aryan 85

Flow:

User Input → Tokenize → Validate → Execute → Save JSON  

---

## 🧾 Supported Commands

Table Management:
CREATE students id name marks  
SHOW TABLES  

Data Insertion:
INSERT students 1 Arayn 85  

Data Query:
SELECT students  
SELECT students marks > 80  

Update Data:
UPDATE students marks = 98 WHERE id == 1  

Delete Data:
DELETE students id == 2  

Exit:
EXIT  

---

## 🛠️ Installation & Setup

### 1. Clone Repository

git clone https://github.com/yourusername/custom-db-cpp.git  
cd custom-db-cpp  

### 2. Add JSON Library (IMPORTANT)

This project uses **nlohmann/json (header-only library)**  

Download from:  
https://github.com/nlohmann/json  
https://github.com/nlohmann/json/releases  

Download file:  
json.hpp  

Place it in the same folder as main.cpp  

---

### 3. Compile

g++ main.cpp -o database -std=c++17  

---

### 4. Run

./database  

---

## 🧪 Example Session

DB> CREATE students id name marks  
Table 'students' created  

DB> INSERT students 1 Aryan 58  
Row inserted into 'students'  

DB> INSERT students 2 Akp 85  
Row inserted into 'students'  

DB> SHOW TABLES  
students  

DB> SELECT students  
id      name    marks  
1       Aryan   58  
2       Akp     85  

DB> SELECT students marks > 60  
[2, Akp, 85]  

DB> UPDATE students marks = 90 WHERE id == 1  
Updated 1 row(s) in 'students'  

DB> SELECT students  
id      name    marks  
1       Aryan   90  
2       Akp   85  

DB> DELETE students id == 2  
Deleted 1 row(s) from 'students'  

DB> SELECT students  
id      name    marks  
1       Aryan   90  

DB> EXIT  
Exiting database  

---

## ⚠️ Limitations

- Only one database file (mydb.json)  
- No joins or complex queries  
- Limited operators (==, <, >)  
- No indexing (linear search)  

---

## 🚀 Future Improvements

- Multiple database support (CREATE DATABASE)  
- SQL-like parser  
- Indexing for faster queries  
- String conditions in WHERE  
- Concurrency support  

---

## 👨‍💻 Author

Aryankumar Panchasara  
B.Tech in Information and Communication Technology  
Dhirubhai Ambani University (Formerly DA-IICT)  


---

## 💡 Notes

- Keep .json tracked if you want to show sample data  
- Ignore .json if you want a clean repo  

---

## 🔥 Final Thoughts

This project demonstrates:
- CLI parsing  
- File-based persistence  
- Basic query engine design  
