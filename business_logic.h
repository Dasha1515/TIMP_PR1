#ifndef BUSINESS_LOGIC_H
#define BUSINESS_LOGIC_H

#include "data_access.h"
using namespace std;

class AccessManager {
    DataAccess* db;
public:
    AccessManager(DataAccess* d) : db(d) {}
    
    bool registerUser(string login, string pass, string email, string phone, string fullName) {
        if (pass.length() < 6) return false;
        if (email.find('@') == string::npos) return false;
        
        User u; u.username = login; u.password = pass; 
        u.email = email; u.phone = phone; u.fullName = fullName;
        u.role = Role::User;
        return db->addUser(u);
    }
    
    bool login(string login, string pass, string& username, Role& role) {
        if (auto* u = db->findUser(login)) {
            if (u->password == pass) {
                username = u->username; role = u->role;
                return true;
            }
        }
        return false;
    }
};

class ProfileManager {
    DataAccess* db;
public:
    ProfileManager(DataAccess* d) : db(d) {}
    
    User* getUserProfile(string username) {
        return db->findUser(username);
    }
    
    void editProfile(string username, string email, string phone, string fullName, string photo) {
        db->updateUser(username, email, phone, fullName, photo);
    }
};

class FileManager {
    DataAccess* db;
public:
    FileManager(DataAccess* d) : db(d) {}
    
    void uploadFile(string username, string filename) {
        Document d; d.filename = filename; d.ownerUsername = username;
        db->addDocument(d);
    }
    
    vector<Document> getUserDocuments(string username) {
        return db->getUserDocs(username);
    }
    
    bool linkFile(int fileId, int appId, string username) {
        return db->linkDocToApp(fileId, appId, username);
    }
};

class RequestManager {
    DataAccess* db;
public:
    RequestManager(DataAccess* d) : db(d) {}
    
    bool submitRequest(string username, string service, string details, 
                      string fullName, string passport, string address, string phone) {
        User* u = db->findUser(username);
        if (!u || u->role != Role::User) return false;
        
        Application a; 
        a.username = username;
        a.fullName = fullName;
        a.serviceType = service;
        a.details = details;
        a.passportData = passport;
        a.address = address;
        a.phone = phone;
        a.status = "подано"; 
        a.cost = db->getPrice(service);
        db->addApplication(a);
        return true;
    }
    
    vector<Application> getUserRequests(string username) {
        return db->getUserApps(username);
    }
    
    vector<Application> getAllRequests(string requester) {
        User* u = db->findUser(requester);
        if (!u || u->role != Role::Administrator) return vector<Application>();
        return db->getAllApps();
    }
    
    bool updateStatus(int id, string status, string admin) {
        User* u = db->findUser(admin);
        if (!u || u->role != Role::Administrator) return false;
        return db->updateAppStatus(id, status, admin);
    }
    
    bool addResult(int id, string result, string admin) {
        User* u = db->findUser(admin);
        if (!u || u->role != Role::Administrator) return false;
        return db->setAppResult(id, result, admin);
    }
    
    vector<string> getServices() { return db->getServices(); }
    double getPrice(string s) { return db->getPrice(s); }
};

class AuditManager {
    DataAccess* db;
public:
    AuditManager(DataAccess* d) : db(d) {}
    
    vector<AuditEntry> getUserHistory(string username) {
        return db->getUserAudit(username);
    }
    
    vector<AuditEntry> getAllAudit(string requester) {
        User* u = db->findUser(requester);
        if (!u || u->role != Role::Administrator) return vector<AuditEntry>();
        return db->getAllAudit();
    }
};

#endif
