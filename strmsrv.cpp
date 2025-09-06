#include "strmsrv.h"
#include <iostream>
#include <fstream>
using namespace std;

// To do - Complete this function
StreamService::StreamService()

{
    // Update as needed
  cUser_ = nullptr;

}

// To do - Complete this function
StreamService::~StreamService()
{
  for (size_t i = 0 ;i<content_.size();i++) {
    delete content_[i];
  }
  for (size_t i = 0 ;i<users_.size();i++) {
    delete users_[i];
  }


}

// Complete - Do not alter
void StreamService::readAndParseData(std::istream& is, Parser& p)
{
    p.parse(is, content_, users_);
    cout << "Read " << content_.size() << " content items." << endl;
    cout << "Read " << users_.size() << " users." << endl;
}

// To do - Complete this function
void StreamService::userLogin(const std::string& uname)
{
  if (cUser_ != nullptr) {
    throw std::runtime_error("Another user logged on");

  }
  if (getUserIndexByName(uname) == -1) {
    throw std::invalid_argument("Invalid username");
  }

  cUser_ = users_[getUserIndexByName(uname)];

}

// To do - Complete this function
void StreamService::userLogout()
{
  cUser_ = nullptr;

}

// To do - Complete this function
std::vector<CID_T> StreamService::searchContent(const std::string& partial) const
{
    std::vector<CID_T> results;
    for(size_t i = 0; i < content_.size(); i++){
        // TO DO - modify this to also push back when the string 'partial'
        //  is contained in the name of the current content. Lookup the string
        //  class documentation to find an appropriate function that can be used
        //  to do this simply.
        if(partial == "*" || content_[i]->name().find(partial) != std::string::npos){
            results.push_back(i);
        }        
    }
    return results;
}

std::vector<CID_T> StreamService::getUserHistory() const {
    throwIfNoCurrentUser();
    return cUser_->history;
}

// To do - Complete this function
void StreamService::watch(CID_T contentID)
{
  throwIfNoCurrentUser();
  
  if (!isValidContentID(contentID)) {
    throw std::range_error("Invalid ID");
  }
  Content* used_content = content_[contentID];

  if (used_content->rating() > cUser_->ratingLimit) {
    throw RatingLimitError("User not permitted to view this content");
  }

  cUser_->history.push_back(contentID);
  used_content->addViewer(cUser_->uname);


}

// To do - Complete this function
void StreamService::reviewShow(CID_T contentID, int numStars)
{
  throwIfNoCurrentUser();

  if (isValidContentID(contentID) != true) {
    throw std::range_error("Invalid ID");

  }
  
  
 if (numStars < 0 || numStars > 5) {
    throw ReviewRangeError("Review should be between 0-5 stars");

  }
  Content* use = content_[contentID];
  use->review(numStars);



}

// To do - Complete this function
CID_T StreamService::suggestBestSimilarContent(CID_T contentID) const
{
    throwIfNoCurrentUser();

    std::vector<User*> SimilarContentUsers;
    for (size_t i = 0;i<users_.size();i++) {
        if (users_[i] != cUser_  && users_[i]->haveWatched(contentID)) {
            SimilarContentUsers.push_back(users_[i]);
        }
    }
    
    int counter[1000] = {0};

    for (size_t i = 0 ;i<SimilarContentUsers.size();i++) {
      std::vector<CID_T>& history = SimilarContentUsers[i]->history;
      for (size_t k = 0;k<history.size();k++) {
        CID_T cid = history[k];
        if (isValidContentID(cid) && cid != contentID && !(cUser_->haveWatched(cid))) {
          counter[cid] = counter[cid] + 1;
        }
      }
    }
  
  int max = 0, loc = -1;
  for (int i = 0; i <1000;i++) {
    if (counter[i]>max && !(cUser_->haveWatched(i))) {
      max = counter[i];
      loc = i;
    }
  }
  return loc;
}

// To do - Complete this function
void StreamService::displayContentInfo(CID_T contentID) const
{
    // Do not alter this
    if(! isValidContentID(contentID)){
        throw std::invalid_argument("Watch: invalid contentID");
    }

    // Call the display abitlity of the appropriate content object



}

// Complete - Do not alter
bool StreamService::isValidContentID(CID_T contentID) const
{
    return (contentID >= 0) && (contentID < (int) content_.size());
}

// Complete - Do not alter
void StreamService::throwIfNoCurrentUser() const
{
    if(cUser_ == NULL){
        throw UserNotLoggedInError("No user is logged in");
    }
}

// Complete - Do not alter
int StreamService::getUserIndexByName(const std::string& uname) const
{
    for(size_t i = 0; i < users_.size(); i++){
        if(uname == users_[i]->uname) {
            return (int)i;
        }
    }
    return -1;
}
