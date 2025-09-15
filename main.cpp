#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>
using namespace std;

string RemoveNonWords(string &word);
void GetJustWords(vector<string> &VectorOfLines, vector<string> &VectorOfWords, ifstream &InputFromFile);
void WordCount(vector<string> VectorOfWords); //option 1
void LastLongest(vector<string> VectorOfWords); //option 2,  derivative of Sorted function
void ReplaceAllNoneAlpha(vector<string> VectorOfWords, ifstream &InputFromFile); //option 3
void Sorted(vector<string> VectorOfWords, ofstream &OutputToFile); //option 4
int main(){
  string userFile;
  cin >> userFile;
  ifstream InFile;
  InFile.open(userFile);
  ofstream OutFile;
  OutFile.open("sorted.txt");
  vector<string> Words;
  vector<string> Lines;

  if(!InFile.is_open()){
    cout << "File not found!" << endl;
    exit(1);
  }

  GetJustWords(Lines, Words, InFile);

   int userChoice;
   while(true){
      cout << "--------------------------------------------------------------" << endl;
      cout << "Please make your choice:" << endl;
      cout << " 0 - Exit" << endl;
      cout << " 1 - Word count" << endl;
      cout << " 2 - Find the longest word that appears the last alphabetically" << endl;
      cout << " 3 - Replace all none alphabetical characters with whitespaces and output the new text on screen" << endl;
      cout << " 4 - Output all words in order of their lengths and alphabetically" << endl;
      cout << "--------------------------------------------------------------" << endl;
      cin >> userChoice;

      if(userChoice == 0){
         break;
      }
      else if(userChoice < 0 || userChoice > 4){
         cout << "Please only enter 0, 1, 2, 3, or 4!" << endl;
      }
      else{
         if(userChoice == 1){
            WordCount(Words);
         }
         else if(userChoice == 2){
            vector<string> WordsCopy = Words;
            LastLongest(WordsCopy);
         }
         else if(userChoice == 3){
            vector<string> LinesCopy = Lines;
            ReplaceAllNoneAlpha(LinesCopy, InFile);
         }
         else if(userChoice == 4){
           vector<string> WordsCopy = Words;
           Sorted(Words, OutFile);
         }
      }
   }

  InFile.close();
  OutFile.close();

    
}
void GetJustWords(vector<string> &VectorOfLines, vector<string> &VectorOfWords, ifstream &InputFromFile){
   string words;
   while(getline(InputFromFile, words)){
      VectorOfLines.push_back(words);
   }
  for(unsigned int i = 0; i < VectorOfLines.size(); i++){
    istringstream IntoWordsVector(VectorOfLines[i]);
    while(IntoWordsVector >> words){
      VectorOfWords.push_back(RemoveNonWords(words));
    }
  }
}

string RemoveNonWords(string &word){
   string JustWord;
   for(char c: word){
      if(isalpha(c)){
         JustWord = JustWord + c;
      }
   }
  return JustWord;
}
void WordCount(vector<string> VectorOfWords){
   int count = 0;
   for(unsigned int i = 0; i < VectorOfWords.size(); i++){
      istringstream extractFromVector(VectorOfWords[i]);
      while(extractFromVector >> VectorOfWords[i]){
         count = count + 1;
      }
   }
   cout << "The number of words in the text is " << count << endl;
}
void LastLongest(vector<string> VectorOfWordsCopy){
   //swapping
   string temp;
   int index;
   for(unsigned int i = 0; i < VectorOfWordsCopy.size() - 1; i++){
      for(unsigned int j = 0; j < VectorOfWordsCopy.size() - i - 1; j++){
         //swap in terms of length; and alphabetical order
         if(VectorOfWordsCopy[j].size() > VectorOfWordsCopy[j+1].size()){
            temp = VectorOfWordsCopy[j];
            VectorOfWordsCopy[j]= VectorOfWordsCopy[j+1];
            VectorOfWordsCopy[j+1] = temp;
         }
         //swap in terms of alphabetical order
         if(VectorOfWordsCopy[j].length() == VectorOfWordsCopy[j+1].length()){
           if(VectorOfWordsCopy[j] > VectorOfWordsCopy[j+1]){
             temp = VectorOfWordsCopy[j];
             VectorOfWordsCopy[j]= VectorOfWordsCopy[j+1];
             VectorOfWordsCopy[j+1] = temp;
           }
         }
      }
   }
   if(!VectorOfWordsCopy.empty()) {
      index = VectorOfWordsCopy.size() - 1;
      cout << "The longest word that appears the last alphabetically is " << VectorOfWordsCopy.at(index) << endl;
   }
   else {
      cout << "Vector is empty" << endl;
   }
}
void ReplaceAllNoneAlpha(vector<string> VectorOfWords, ifstream &InputFromFile){
   string EveryLine;
   while(getline(InputFromFile, EveryLine)){
      VectorOfWords.push_back(EveryLine);
   }
   for(unsigned int i = 0; i < VectorOfWords.size(); i++){
      for(unsigned int j = 0; j < VectorOfWords[i].size(); j++){
         if(!isalpha(VectorOfWords[i][j])){
            VectorOfWords[i][j] = ' ';
         }
      }
   }
   for(unsigned int i = 0; i < VectorOfWords.size(); i++){
      cout << VectorOfWords[i] << endl;
   }
}
void Sorted(vector<string> VectorOfWords, ofstream &OutputToFile){
 //swapping
 string temp;
 for(unsigned int i = 0; i < VectorOfWords.size() - 1; i++){
    for(unsigned int j = 0; j < VectorOfWords.size() - 1; j++){
       //swap in terms of length
       if(VectorOfWords[j].size() > VectorOfWords[j+1].size()){
         temp = VectorOfWords[j];
         VectorOfWords[j]= VectorOfWords[j+1];
         VectorOfWords[j+1] = temp;
       }
       //swap in terms of alphabetical order
       if(VectorOfWords[j].length() == VectorOfWords[j+1].length()){
          if(VectorOfWords[j] > VectorOfWords[j+1]){
             temp = VectorOfWords[j];
             VectorOfWords[j]= VectorOfWords[j+1];
             VectorOfWords[j+1] = temp;
          }
       }
    }
 }
  //print out to file
  for(unsigned int i = 0; i < VectorOfWords.size(); i++){
    stringstream iss(VectorOfWords[i]);
    while(iss >> VectorOfWords[i]){
      OutputToFile << VectorOfWords[i] << endl;
      //cout << VectorOfWords[i] << endl;
    }
  }
}