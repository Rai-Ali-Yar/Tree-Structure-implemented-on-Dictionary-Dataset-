#include<iostream>
#include<string>
#include<stack>
#include<sstream>
#include<fstream>
#include<vector>
#include<conio.h>
#include <cstdlib>
#include <windows.h>
using namespace std;
void color(int color);
void color(int textColor, int bgColor);
int count_suggestions;
void loading();
class Trie {
public:
	class node {
	public:
		stack <string >meaning;
		bool end;
		node* next[26];
		node() {
			end = false;
			for (int i = 0; i < 26; i++)
			{
				next[i] = nullptr;
			}
		}
	};
	node* trie;
	Trie(string filename)
	{
		trie = new node();
		loadDictionary(filename);
	}

	void loadDictionary(string filename)
	{
		ifstream fin;

		fin.open(filename);
		if (fin.fail())
		{
			cout << "Error in opening the file" << endl;
			return;
		}
		else {
			loading();
			string meaning, word, line;
			while (getline(fin, line))
			{
				istringstream ss(line);
				getline(ss, meaning, '|');
				getline(ss, word, '|');
				if (!meaning.empty() && !word.empty())
				{
					insert(word, meaning);
				}
			}
			fin.close();
			cout << "Dictionary is loaded " << endl;
		}
	}
	void insert(string word, string meaning)
	{
		int i = 0;
		node* it = trie;
		node* temp_curr = search_duplication(word);

		if (temp_curr)
		{
			stack<string>temp;
			bool flag = false;
			while (!temp_curr->meaning.empty())
			{
				if (temp_curr->meaning.top() == meaning)
				{
					flag = true;
					break;
				}
				temp.push(temp_curr->meaning.top());
				temp_curr->meaning.pop();
			}
			while (!temp.empty())
			{
				temp_curr->meaning.push(temp.top());
				temp.pop();
			}
			if (flag)
			{
				return;
			}
			if (!flag)
			{
				temp_curr->meaning.push(meaning);
				temp_curr->end = true;
			}
		}
		else
		{
			while (i < word.size())
			{
				if (it->next[word[i] - 'a'] == nullptr)
					it->next[word[i] - 'a'] = new node();
				it = it->next[word[i] - 'a'];
				i++;
			}
			it->meaning.push(meaning);
			it->end = true;
		}


	}
	bool search(string word)
	{
		system("color B5");
		int i = 0;
		node* it = trie;
		while (i < word.size())
		{
			if (it->next[word[i] - 'a'] == nullptr) {
				return false;
			}
			it = it->next[word[i] - 'a'];
			i++;
		}
		stack <string>temp_meaning;
		if (!it->end) {
			return it->end;
		}


		while (!it->meaning.empty())
		{
			temp_meaning.push(it->meaning.top());
			it->meaning.pop();

		}
		if (it->end) {
			cout << "\n\t\t\t\t\t Meanings are the Following \n";
		}
		while (!temp_meaning.empty())
		{
			it->meaning.push(temp_meaning.top());

			cout << "\t\t\t\t\t --> " << temp_meaning.top();
			temp_meaning.pop();
		}
		cout << endl;
		return it->end;
	}


	node* search_duplication(string word) {
		int i = 0;
		node* it = trie;
		while (i < word.size())
		{
			if (it->next[word[i] - 'a'] == nullptr) {
				return nullptr;
			}
			it = it->next[word[i] - 'a'];
			i++;
		}
		if (it->end)
		{
			return it;
		}
		return nullptr;
	}
	void addWord(string word, string meaning, string filename)
	{
		if (search(word)) {
			cout << "\t\t\t\t Word Already Exist in Dictionary \n";
			return;
		}
		string choice_yesno;
		cout << "\t\t\t\t Do you want to Add this word Yes or No(press any key) : ";
		cin >> choice_yesno;
		if (choice_yesno == "Yes" || choice_yesno == "yes")
		{
			insert(word, meaning);
			cout << "\t\t\t\t Word and meaning are saved in Dictionary\n\n";
			cout << "\t\t\t\tThank For you Addition \n";
		}
		else {
			cout << "\t\t\t\t We Respect Your desicion\n";
		}

	}
	void update(string word)
	{
		node* exist = search_duplication(word);
		if (!exist)
		{
			cout << "\n\t\t\t\t" << word << " Does not Exists in dictionary" << endl;
			return;
		}
		string choice_yesno;
		cout << "\t\t\t\t Do you want to Add new meaning Yes or No(press any key) : ";
		cin >> choice_yesno;
		if (choice_yesno == "Yes" || choice_yesno == "yes")
		{
			search(word);
			string newmean, mean;
			cout << "\t\t\t\tChoose a Meaning you want to Update : ";
			cin >> mean;
			stack<string>temp;
			bool flag = false;
			while (!exist->meaning.empty())
			{
				if (exist->meaning.top() == mean)
				{
					cout << "\t\t\t\tEnter New Meaning : ";
					cin >> newmean;
					exist->meaning.pop();
					exist->meaning.push(newmean);
					flag = true;
					break;
				}
				temp.push(exist->meaning.top());
				exist->meaning.pop();
			}
			while (!temp.empty())
			{
				exist->meaning.push(temp.top());
				temp.pop();
			}
			if (!flag)
			{
				cout << "\t\t\t\tInvalid Meaning" << endl;
				return;
			}
		}
		else {
			cout << "\t\t\t\t We Respect Your desicion\n";
		}

	}
	//---------DELETION-----------//
	void deleteword(string word)
	{
		node* exist = search_duplication(word);
		if (!exist)
		{
			cout << "\n\t\t\t\t" << word << " Does not Exist in Dictionary" << endl;
			return;
		}
		string choice_yesno;
		cout << "\t\t\t\t Do you want to delete this word Yes or No(press any key) : ";
		cin >> choice_yesno;
		if (choice_yesno == "Yes" || choice_yesno == "yes")
		{
			exist->end = false;
			while (!exist->meaning.empty()) {
				exist->meaning.pop();
			}
			cout << "\t\t\t\t\n" << word << " has been successfully deleted..." << endl;
			return;
		}
		else {
			cout << "\t\t\t\t We Respect Your desicion\n";
		}
		return;
	}


	void saveNode(node* current, string currentWord, ofstream& fout) {
		for (int i = 0; i < 26; i++) {
			if (current->next[i] != nullptr) {
				char nextChar = 'a' + i;
				saveNode(current->next[i], currentWord + nextChar, fout);
			}
		}

		if (current->end) {
			while (!current->meaning.empty())
			{
				fout << current->meaning.top() << "|" << currentWord << "|" << endl;
				current->meaning.pop();
			}
		}
	}

	void saveDictionary(string filename)
	{
		ofstream fout(filename);
		if (!fout.is_open()) {
			cout << "\t\t\t\tError in opening the file for saving." << endl;
			return;
		}

		cout << "\n\n\n\t\t\t\tSaving dictionary..." << endl;
		saveNode(trie, "", fout);
		fout.close();
		cout << "\n\t\t\t\tDictionary saved " << endl;
	}


	void suggestion(string& word) {
		color(2, 11);
		node* it = trie;
		for (auto c : word) {
			if (!it->next[c - 'a']) {
				cout << "\t\t\t\t\tNo suggestion\n";
			}
			it = it->next[c - 'a'];
		}
		vector<string> res;
		printsuggestion(it, word, res, "");
		count_suggestions = 0;
		for (auto c : res) {
			if (count_suggestions == 10) {
				break;
			}
			cout << "\t\t\t\t\t-" << word << c << "\n";
			count_suggestions++;
		}


	}
	void printsuggestion(node* it, string& word, vector<string>& res, string cur) {
		if (it == NULL) {
			return;
		}
		if (it->end) {
			res.push_back(cur);
		}
		for (int i = 0; i < 26; i++)
		{
			if (it->next[i]) {
				printsuggestion(it->next[i], word, res, cur + char('a' + i));
			}
		}
	}
	///////////////////new




};
void moveCursorUp(int lines) {

	for (int i = 0; i < lines; ++i) {
		cout << "\033[F";  // Move cursor up (CSI A)
		cout << "\033[K";  // Clear line from cursor to end (CSI K)
	}
}
void color(int color)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void color(int textColor, int bgColor)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), textColor | (bgColor << 4));
}
void frontpage() {
	system("color 81");
	color(4, 14);
	cout << "#++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++#" << endl;
	cout << "+";
	color(1, 10);
	cout << " |\\     ======       ====   =======  ======        ====          ||=         ||          ==          =====    =      =";
	color(4, 14);
	cout << "++";
	color(1, 10);
	Sleep(250);
	cout << " | \\      ||       ==          ||      ||       ==      ==       || =        ||         = =         ||    ==  =     = ";
	color(4, 14);
	cout << "++";
	color(1, 10);
	Sleep(250);
	cout << " |  \\     ||     ==            ||      ||     ==          ==     ||  =       ||        =   =        ||     ==  =   =  ";
	color(4, 14);
	cout << "++";
	color(1, 10);
	Sleep(250);
	cout << " |   \\    ||    ==             ||      ||   ==             ==    ||   =      ||       =     =       ||    ==    = =   ";
	color(4, 14);
	cout << "++";
	color(1, 10);
	Sleep(250);
	cout << " |    \\   ||   ==              ||      ||  ==                ==  ||    =     ||      =       =      ||  ==       =    ";
	color(4, 14);
	cout << "++";
	color(4, 11);
	Sleep(250);
	cout << " |    /   ||    ==             ||      ||   ==               ==  ||     =    ||     ===========     ||==         =    ";
	color(4, 14);
	cout << "++";
	color(4, 11);
	Sleep(250);
	cout << " |   /    ||      ==           ||      ||    ==             ==   ||      =   ||    =           =    ||  ==       =    ";
	color(4, 14);
	cout << "++";
	color(4, 11);
	Sleep(250);
	cout << " |  /     ||        ==         ||      ||      ==         ==     ||       =  ||   =             =   ||    ==     =    ";
	color(4, 14);
	cout << "++";
	color(4, 11);
	Sleep(250);
	cout << " | /      ||          ==       ||      ||        ==    ==        ||        = ||  =               =  ||      ==   =    ";
	color(4, 14);
	cout << "++";
	color(4, 11);
	Sleep(250);
	cout << " |/      =====          ===    ||    ======         ===          ||         =|| =                 = ||       ==  =    ";
	color(4, 14);
	cout << "+#++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++#\n";
	color(0, 10);

	cout << "\n\n\n\t\t\tExplore words, meanings, and more! \n";
	cout << "\n\t\t\tPress Any key to Start \n";
	_getch();
}


void loading()
{
	system("color 0a");
	cout << "\n\n\n\t\t\t\ Loading the Dictionary \n\n";
	char a = 177, b = 219;
	cout << "\t\t\t";
	for (int i = 0; i <= 30; i++)
		cout << a;
	cout << "\r";
	cout << "\t\t\t";
	for (int i = 0; i <= 30; i++)
	{
		Sleep(50);
		cout << b;
		for (int j = 0; j <= 1e8; j++);
	}

	system("CLS");
}
void setConsoleFontSize(int fontSize) {
	CONSOLE_FONT_INFOEX fontInfo = {};
	fontInfo.cbSize = sizeof(fontInfo);
	fontInfo.dwFontSize.Y = fontSize;  // Set the font size (height) in pixels

	SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &fontInfo);
}
int menu() {
	system("cls");
	system("color 92");
	color(2, 11);
	cout << "\n\n\t\t\t+=====================================================+\n";
	cout << "\t\t\t||                    ";
	color(4, 14);
	cout << "DICTIONARY";
	color(2, 11);
	cout << "                     ||\n";
	cout << "\t\t\t|+===================================================+|\n";
	cout << "\t\t\t|>                   ";
	color(4, 11);
	cout << "MAIN MENU";
	color(2, 11);
	cout << "                      < |\n";

	cout << "\t\t\t|+---------------------------------------------------+|\n";
	cout << "\t\t\t|-                                                   -|\n";
	cout << "\t\t\t|-             1 ->  SEARCH a Word                   -|\n";
	cout << "\t\t\t|-             2 ->  ADD a Word                      -|\n";
	cout << "\t\t\t|-             3 ->  DELETE a Word                   -|\n";
	cout << "\t\t\t|-             4 ->  UPDATE a Word                   -|\n";
	cout << "\t\t\t|-             5 ->  Word Suggestion                 -|\n";
	cout << "\t\t\t|-                                                   -|\n";
	cout << "\t\t\t|+===================================================+|\n";
	while (1)
	{
		cout << "\t\t\t\t\tEnter Choice : ";
		int choice = _getch();
		choice = choice - 48;
		cout << choice;
		if (choice >= 1 && choice <= 5)
		{
			return choice;
		}
		else {
			cout << "\n\t\t\t\t\t CHOICE IS BETWEEN 1 - 5 \n";
		}
	}
}
int main() {
	int fontSize = 18;
	setConsoleFontSize(fontSize);
	frontpage();
	string word, choice;


	Trie myTrie("Dictionary.txt");

	while (1) {
		switch (menu())
		{
		case 1:
		{
			while (1) {
				system("cls");
				system("color B2");
				color(2, 11);
				cout << "\n\n\t\t\t+=====================================================+\n";
				cout << "\t\t\t||                    ";
				color(4, 14);
				cout << "DICTIONARY";
				color(2, 11);
				cout << "                     ||\n";
				cout << "\t\t\t|+===================================================+|\n";
				cout << "\t\t\t|>                   ";
				color(4, 11);
				cout << "SEARCH  WORD ";
				color(2, 11);
				cout << "                  < |\n";

				cout << "\t\t\t|+---------------------------------------------------+|\n";
				cout << "\t\t\t|-                                                   -|\n";

				string str, word_enter;

				int count = 1;
				while (true) {
					char ch = _getch();

					if (count != 1)
					{
						moveCursorUp(count_suggestions + 2);
						cout << "\t\t\t\t\t ENTER the Word : " << word_enter;
					}
					else
					{
						cout << "\t\t\t\t\t ENTER the Word : ";
					}
					count++;
					if (ch == 13) { // ASCII code for 'Enter' key
						break;
					}
					word_enter += ch;
					cout << ch << endl;
					str += ch;
					myTrie.suggestion(str);
					cout << "\t\t\t\tSuggestions will update as you type Press 'Enter' to SEARCH" << endl;
				}

				bool chk = myTrie.search(word_enter);
				if (!chk) {
					cout << "\n\t\t\t\t Word Doesn't Exsist in Dictionary\n";

				}

				cout << "\n\t\t\t|+===================================================+|";
				cout << "\n\t\t\t|   1 ->  Do You want to Search another word         ||";
				cout << "\n\t\t\t|   2 ->  Do You want to Go back to Main Menu        ||";
				cout << "\n\t\t\t|                                                    ||";
				cout << "\n\t\t\t|        Press Any key to exit                       ||";
				cout << "\n\t\t\t|+===================================================+|";
				cout << "\n\t\t\t\t\tEnter Choice :";
				cin >> choice;
				if (choice == "1")
				{
					continue;
				}
				else
				{
					break;
				}
			}
			break;
		}
		case 2:
		{
			while (1) {
				system("cls");
				system("color B2");
				color(2, 11);
				cout << "\n\n\t\t\t+=====================================================+\n";
				cout << "\t\t\t||                    ";
				color(4, 14);
				cout << "DICTIONARY";
				color(2, 11);
				cout << "                     ||\n";
				cout << "\t\t\t|+===================================================+|\n";
				cout << "\t\t\t|>                   ";
				color(4, 11);
				cout << "ADD  WORD ";
				color(2, 11);
				cout << "                     < |\n";

				cout << "\t\t\t|+---------------------------------------------------+|\n";
				cout << "\t\t\t|-                                                   -|\n";
				cout << "\t\t\t\t\tEnter The new word : ";
				string newword;
				cin >> newword;
				cout << "\t\t\t\t\tEnter The Meaning  : ";
				string newmean;
				cin >> newmean;
				myTrie.addWord(newword, newmean, "Dictionary.txt");

				cout << "\n\t\t\t|+===================================================+|";
				cout << "\n\t\t\t|   1 ->  Do You want to Add another word            ||";
				cout << "\n\t\t\t|   2 ->  Do You want to Go back to Main Menu        ||";
				cout << "\n\t\t\t|                                                    ||";
				cout << "\n\t\t\t|        Press Any key to exit                       ||";
				cout << "\n\t\t\t|+===================================================+|";
				cout << "\n\t\t\t\t\tEnter Choice :";
				cin >> choice;
				if (choice == "1")
				{
					continue;
				}
				else
				{
					break;
				}
			}
			break;
		}
		case 3:
		{
			while (1)
			{


				system("cls");
				system("color B2");
				color(2, 11);
				cout << "\n\n\t\t\t+=====================================================+\n";
				cout << "\t\t\t||                    ";
				color(4, 14);
				cout << "DICTIONARY";
				color(2, 11);
				cout << "                     ||\n";
				cout << "\t\t\t|+===================================================+|\n";
				cout << "\t\t\t|>                   ";
				color(4, 11);
				cout << "DELETE  WORD ";
				color(2, 11);
				cout << "                  < |\n";

				cout << "\t\t\t|+---------------------------------------------------+|\n";
				cout << "\t\t\t|-                                                   -|\n";
				cout << "\t\t\t\tEnter the  word to delete : ";
				string newword;
				cin >> newword;
				myTrie.deleteword(newword);

				cout << "\n\t\t\t|+===================================================+|";
				cout << "\n\t\t\t|   1 ->  Do You want to Delete another word          ||";
				cout << "\n\t\t\t|   2 ->  Do You want to Go back to Main Menu        ||";
				cout << "\n\t\t\t|                                                    ||";
				cout << "\n\t\t\t|        Press Any key to exit                       ||";
				cout << "\n\t\t\t|+===================================================+|";
				cout << "\n\t\t\t\t\tEnter Choice :";
				cin >> choice;
				if (choice == "1")
				{
					continue;
				}
				else
				{
					break;
				}
			}
			break;
		}
		case 4:
		{
			while (true)
			{


				system("cls");
				system("color B2");
				color(2, 11);
				cout << "\n\n\t\t\t+=====================================================+\n";
				cout << "\t\t\t||                    ";
				color(4, 14);
				cout << "DICTIONARY";
				color(2, 11);
				cout << "                     ||\n";
				cout << "\t\t\t|+===================================================+|\n";
				cout << "\t\t\t|>                   ";
				color(4, 11);
				cout << "UPDATE  WORD ";
				color(2, 11);
				cout << "                  < |\n";

				cout << "\t\t\t|+---------------------------------------------------+|\n";
				cout << "\t\t\t|-                                                   -|\n";
				cout << "\t\t\t\tEnter the  word to Update meaning : ";
				string newword;
				cin >> newword;
				myTrie.update(newword);

				cout << "\n\t\t\t|+===================================================+|";
				cout << "\n\t\t\t|   1 -> Do You want to Update another meaning       ||";
				cout << "\n\t\t\t|   2 ->  Do You want to Go back to Main Menu        ||";
				cout << "\n\t\t\t|                                                    ||";
				cout << "\n\t\t\t|        Press Any key to exit                       ||";
				cout << "\n\t\t\t|+===================================================+|";
				cout << "\n\t\t\t\t\tEnter Choice :";
				cin >> choice;
				if (choice == "1")
				{
					continue;
				}
				else
				{
					break;
				}
			}


			break;
		}
		case 5: {
			while (1) {
				system("cls");
				system("color B2");
				color(2, 11);
				cout << "\n\n\t\t\t+=====================================================+\n";
				cout << "\t\t\t||                    ";
				color(4, 14);
				cout << "DICTIONARY";
				color(2, 11);
				cout << "                     ||\n";
				cout << "\t\t\t|+===================================================+|\n";
				cout << "\t\t\t|>                   ";
				color(4, 11);
				cout << "Suggestions ";
				color(2, 11);
				cout << "                   < |\n";

				cout << "\t\t\t|+---------------------------------------------------+|\n";
				cout << "\t\t\t|-                                                   -|\n";

				string str, word_enter;

				int count = 1;
				while (true) {
					char ch = _getch();

					if (count != 1)
					{
						moveCursorUp(count_suggestions + 2);
						cout << "\t\t\t\t\t ENTER the Word : " << word_enter;
					}
					else
					{
						cout << "\t\t\t\t\t ENTER the Word : ";
					}
					count++;
					if (ch == 13) { // ASCII code for 'Enter' key
						break;
					}
					word_enter += ch;
					cout << ch << endl;
					str += ch;
					myTrie.suggestion(str);
					cout << "\t\t\t\tSuggestions will update as you type Press 'Enter' to finish" << endl;

					cout << "\n\t\t\t|+===================================================+|";
					cout << "\n\t\t\t|   1 -> Do You want to Update another meaning       ||";
					cout << "\n\t\t\t|   2 ->  Do You want to Go back to Main Menu        ||";
					cout << "\n\t\t\t|                                                    ||";
					cout << "\n\t\t\t|        Press Any key to exit                       ||";
					cout << "\n\t\t\t|+===================================================+|";
					cout << "\n\t\t\t\t\tEnter Choice :";
					cin >> choice;
					if (choice == "1")
					{
						continue;
					}
					else
					{
						break;
					}
				}
			}
			break;
		}
		default:
			break;
		}
		if (choice == "2")
		{
			continue;
		}
		else
		{
			break;
		}
	}
	system("cls");
	loading();
	system("cls");
	myTrie.saveDictionary("Dictionary.txt");

	return 0;
}
