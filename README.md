# Tree-Structure-implemented-on-Dictionary-Dataset-
50,000 Words and Meanings DataSet Being structered on Tree Structure Giving time complexity of  O(log n)

# 📖 Dictionary Management System

A **C++ based Dictionary Application** that allows users to search, add, update, delete, and suggest words with their meanings. The project demonstrates **Object-Oriented Programming (OOP)** concepts, **file handling**, and **tree-based data structures** for efficient word storage and retrieval.

---

## 🚀 Features

### 🔄 LoadDictionary()
- Loads all words and their meanings from `Dictionary.txt` into a **Tree data structure** at program startup.  
- Displays a loading screen: *“Dictionary is loading”*.  
- Ensures fast search and retrieval using tree nodes.

### ➕ AddWord()
- Add a new word with its meaning if it doesn’t already exist.  
- If the word exists, a popup shows: *“Word already exists”*.  
- Newly added words are stored persistently for future searches.

### 🔍 SearchWord()
- Search for any word in the dictionary.  
- If found → displays the meaning.  
- If not found → shows: *“Word not found”*.  
- Central hub for all operations (search, delete, update, suggest).

### ❌ DeleteWord()
- Delete a word if it exists in the dictionary.  
- Confirmation popup: *“Do you want to delete word?”* with **Yes/No** options.  

### ✏️ UpdateWord()
- Update the meaning of an existing word.  
- Navigates to an **Update Page** showing the current meaning.  
- After editing, confirmation popup: *“Do you want to update word?”* with **Yes/No** options.  

### 💡 WordSuggestion()
- Provides up to **10 word suggestions** based on the input prefix.  
- Helps users find words quickly and avoid spelling mistakes.  

---

## 🛠️ Technologies Used
- **C++** (Core implementation)  
- **OOP Concepts** (Classes, Inheritance, Polymorphism)  
- **File Handling** (`Dictionary.txt` for persistent storage)  
- **Tree Data Structure** (Efficient word storage & retrieval)  
- **Basic GUI / Console Popups** (for user interaction)  


---

## 📖 How to Run

1. Clone the repository:
   ```bash
   git clone https://github.com/Rai-Ali-Yar/Tree-Structure-implemented-on-Dictionary-Dataset.git
   ```

---

## 🎯 Learning Outcomes
- Implementation of **tree-based data structures** in C++  
- Practical use of **file handling** for persistent storage  
- Application of **OOP principles** in real-world projects  
- Building an **interactive dictionary system**  

---


## 📜 License
This project is for **educational purposes only**. Feel free to fork and modify for learning.

---

