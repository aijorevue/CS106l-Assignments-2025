/*
 * CS106L Assignment 2: Marriage Pact
 * Created by Haven Whitney with modifications by Fabio Ibanez & Jacob Roberts-Baca.
 *
 * Welcome to Assignment 2 of CS106L! Please complete each STUDENT TODO
 * in this file. You do not need to modify any other files.
 *
 */

#include <fstream>
#include <iostream>
#include <queue>
#include <set>
#include <string>
#include <unordered_set>
#include<sstream>
#include<cctype>
std::string kYourName = "Aijo Karen"; // Don't forget to change this!

/**
 * Takes in a file name and returns a set containing all of the applicant names as a set.
 *
 * @param filename  The name of the file to read.
 *                  Each line of the file will be a single applicant's name.
 * @returns         A set of all applicant names read from the file.
 *
 * @remark Feel free to change the return type of this function (and the function
 * below it) to use a `std::unordered_set` instead. If you do so, make sure
 * to also change the corresponding functions in `utils.h`.
 */
std::set<std::string> get_applicants(std::string filename) {
  std::set<std::string> A_list;
  std::ifstream file(filename);

  std::string line;
  while(std::getline(file,line)){  
    A_list.insert(line);
  }
  return A_list;
}

/**
 * Takes in a set of student names by reference and returns a queue of names
 * that match the given student name.
 *
 * @param name      The returned queue of names should have the same initials as this name.
 * @param students  The set of student names.
 * @return          A queue containing pointers to each matching name.
 */
std::string Get_upper(const std::string& name){
  std::string al;
  if(name.empty()){
    return al;
  }
  for(size_t i=0;i<name.size();i++){
    if(i==0){
      al+=name[i];
    }
    if(name[i]==' '&&(i+1)<name.size()){
      al+=name[i+1];
    }
  }
  return al;
}
std::queue<const std::string*> find_matches(std::string name, std::set<std::string>& students) {
  // STUDENT TODO: Implement this function.
  std::queue<const std::string*>result;
  std::string true_name=Get_upper(name);  
  for(const std::string& studentName:students){
    if(true_name==Get_upper(studentName)){
      result.push(&studentName);
    }
  }
  return result;
}

/**
 * Takes in a queue of pointers to possible matches and determines the one true match!
 *
 * You can implement this function however you'd like, but try to do something a bit
 * more complicated than a simple `pop()`.
 *
 * @param matches The queue of possible matches.
 * @return        Your magical one true love.
 *                Will return "NO MATCHES FOUND." if `matches` is empty.
 */
std::string get_match(std::queue<const std::string*>& matches) {
  // STUDENT TODO: Implement this function.
  while(!matches.empty()){
    const std::string *name=matches.front();
    matches.pop();
    if(name->find("i")!=std::string::npos){
      return *name;
    }
  }
  return "";
}

/* #### Please don't remove this line! #### */
#include "autograder/utils.hpp"
