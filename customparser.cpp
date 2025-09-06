// Complete me
#include "customparser.h"
#include <iostream>
#include <sstream>

using namespace std;

const char* error_msg_1 = "Cannot read integer n";
const char* error_msg_2 = "Error in content parsing";
const char* error_msg_3 = "Error in user parsing";

// To Do - Complete this function
void CustomFormatParser::parse(std::istream& is, std::vector<Content*>& content, std::vector<User*>& users)
{
    content.clear();
    users.clear();

    int amount_of_content;
    is >> amount_of_content;
    if (is.fail()) {
      throw ParserError(error_msg_1);
    }
    for (int i = 0;i<amount_of_content;i++) {
        int type, num_reviews, stars, rating, ep = 0;
        string name;
        int id;
        is >> id;
        if (!(is>>type)) {
          throw ParserError(error_msg_2);
        }

        is >> std::ws;
        if (!getline(is,name)) {
          throw ParserError(error_msg_2);
        }
        cout << "name:" << name << endl;

        if (!(is>>num_reviews>>stars>>rating)) {
          throw ParserError(error_msg_2);
        }
        cout << "Rating:" << rating << endl;
        Content* cont = nullptr;

        if (type == 0) {
          cont = new Movie(id, name, num_reviews, stars, rating);
        }
        else if (type == 1) {
          if (!(is>>ep)) {
            throw ParserError(error_msg_2);
          }
          cont = new Series(id, name, num_reviews, stars, rating, ep);
        }
        else {
          throw ParserError(error_msg_2);
        }

        string dummy2;
        getline(is,dummy2);
        string viewer_line;
        getline(is, viewer_line);
        cout << "Viewer line:" << viewer_line << endl;
        if (!viewer_line.empty()) {
          stringstream ss(viewer_line);
          string viewer;
          while(ss>>viewer) {
            cont->addViewer(viewer);
          }
        }


        content.push_back(cont);
      }

      is >> std::ws;
      string us_name;
      while (is >> us_name) {
        int rating;
        cout << "Username:" << us_name << endl;
        if (!(is >> rating)) {
          throw ParserError(error_msg_3);
        }
        string dummy;
        getline(is,dummy);
        User* user = new User(us_name,rating);
        string data;
        getline(is,data);
        cout << "Data: " << data << endl;
        if (!data.empty()) {
          stringstream ss1(data);
          int user_id;
          while(ss1>>user_id) {
            user->addToHistory(user_id);
          }
        }
        users.push_back(user);
      }
}
