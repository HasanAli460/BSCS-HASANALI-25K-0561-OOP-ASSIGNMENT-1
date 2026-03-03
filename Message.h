#pragma once
#include <iostream>
#include <string>
using namespace std;

// Message class - when buyer wants to contact seller about a listing
// on pakwheels there is a "send message" button on each listing
// so i made this class to store those messages

class Message {
private:
    string messageID;
    string senderID;
    string receiverID;
    string content;
    const string timestamp;  // const because once message is sent, time cant be changed
    bool readStatus;         

public:

    
    Message(string id, string sender, string receiver, string text, string time)
        : timestamp(time) {
        messageID = id;
        senderID = sender;
        receiverID = receiver;
        content = text;
        readStatus = false;  
    }

    // copy constructor for time stamp
    Message(const Message& other) : timestamp(other.timestamp) {
        messageID = other.messageID;
        senderID = other.senderID;
        receiverID = other.receiverID;
        content = other.content;
        readStatus = other.readStatus;
    }

    // getters
    string getMessageID() const { return messageID; }
    string getSenderID() const { return senderID; }
    string getReceiverID() const { return receiverID; }
    string getContent() const { return content; }
    string getTimestamp() const { return timestamp; }
    bool getReadStatus() const { return readStatus; }

    
    void setContent(string c) { content = c; }

    void displayMessage() const {
        cout << "-----------------------------" << endl;
        cout << "[" << timestamp << "]" << endl;
        cout << "From: " << senderID << "  -->  To: " << receiverID << endl;
        cout << "Message: " << content << endl;

        if (readStatus)
            cout << "Status: Read" << endl;
        else
            cout << "Status: Unread" << endl;
    }

    
    void markAsRead() {
        readStatus = true;
    }

    // returns first 30 characters - for inbox preview like gmail
    string getPreview() const {
        if (content.length() > 30)
            return content.substr(0, 30) + "...";
        else
            return content;
    }

    
    bool isFromSender(string id) const {
        if (senderID == id)
            return true;
        else
            return false;
    }
};
