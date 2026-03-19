#ifndef DATA_ACCESS_H
#define DATA_ACCESS_H

#include "data_structures.h"
#include <vector>
#include <algorithm>
#include <ctime>
using namespace std;

class DataAccess {
private:
    vector<User> users;
    vector<Application> applications;
    vector<Document> documents;
    vector<AuditEntry> auditLog;
    
    string getTime() {
        time_t now = time(nullptr);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", localtime(&now));
        return string(buf);
    }
    
public:
    DataAccess() {
        User admin; admin.id = 1; admin.username = "admin"; 
        admin.password = "admin123"; admin.role = Role::Administrator;
        admin.email = "admin@system.com"; admin.phone = "+70000000000";
        admin.fullName = "Администратор Системы";
        users.push_back(admin);
        
        User user; user.id = 2; user.username = "user"; 
        user.password = "user123"; user.role = Role::User;
        user.email = "user@mail.com"; user.phone = "+71111111111";
        user.fullName = "Иванов Иван Иванович";
        users.push_back(user);
        
        Application app1; app1.id = 101; app1.username = "user";
        app1.fullName = "Иванов Иван Иванович";
        app1.serviceType = "Справка"; app1.status = "подано";
        app1.submissionDate = "2024-12-01"; app1.cost = 200;
        app1.details = "С места работы";
        app1.passportData = "4510 123456";
        app1.address = "г. Москва, ул. Ленина, д.1";
        app1.phone = "+71111111111";
        applications.push_back(app1);
        
        Application app2; app2.id = 102; app2.username = "user";
        app2.fullName = "Иванов Иван Иванович";
        app2.serviceType = "Загранпаспорт"; app2.status = "в обработке";
        app2.submissionDate = "2024-12-02"; app2.cost = 5000;
        app2.details = "Новый загранпаспорт";
        app2.passportData = "4510 123456";
        app2.address = "г. Москва, ул. Ленина, д.1";
        app2.phone = "+71111111111";
        applications.push_back(app2);
        
        Document doc1; doc1.id = 1; doc1.filename = "pasport.pdf";
        doc1.uploadDate = "2024-12-01 10:30"; doc1.ownerUsername = "user";
        doc1.applicationId = 101;
        documents.push_back(doc1);
        
        Document doc2; doc2.id = 2; doc2.filename = "photo.jpg";
        doc2.uploadDate = "2024-12-02 14:15"; doc2.ownerUsername = "user";
        doc2.applicationId = 0;
        documents.push_back(doc2);
    }
    
    void addAuditEntry(const string& username, const string& action, const string& details) {
        AuditEntry entry;
        entry.timestamp = getTime();
        entry.action = action;
        entry.username = username;
        entry.details = details;
        auditLog.push_back(entry);
    }
    
    User* findUser(const string& username) {
        for (auto& u : users) if (u.username == username) return &u;
        return nullptr;
    }
    
    bool addUser(const User& u) {
        if (findUser(u.username)) return false;
        users.push_back(u);
        users.back().id = users.size();
        addAuditEntry(u.username, "REGISTER", "Новый пользователь: " + u.fullName);
        return true;
    }
    
    void updateUser(const string& username, const string& email, const string& phone, const string& fullName, const string& photo) {
        if (auto* u = findUser(username)) {
            if (!email.empty()) u->email = email;
            if (!phone.empty()) u->phone = phone;
            if (!fullName.empty()) u->fullName = fullName;
            if (!photo.empty()) u->profilePhoto = photo;
            addAuditEntry(username, "PROFILE_UPDATE", "Профиль обновлен");
        }
    }
    
    void addApplication(const Application& a) {
        applications.push_back(a);
        applications.back().id = 100 + applications.size();
        applications.back().submissionDate = getTime();
        addAuditEntry(a.username, "APPLICATION_SUBMIT", "Услуга: " + a.serviceType + ", ФИО: " + a.fullName);
    }
    
    vector<Application> getUserApps(const string& username) {
        vector<Application> res;
        for (auto& a : applications) if (a.username == username) res.push_back(a);
        return res;
    }
    
    vector<Application> getAllApps() { return applications; }
    
    Application* findApp(int id) {
        for (auto& a : applications) if (a.id == id) return &a;
        return nullptr;
    }
    
    bool updateAppStatus(int id, const string& status, const string& admin) {
        if (auto* a = findApp(id)) {
            a->status = status;
            addAuditEntry(admin, "STATUS_CHANGE", "Заявление " + to_string(id) + " -> " + status);
            return true;
        }
        return false;
    }
    
    bool setAppResult(int id, const string& result, const string& admin) {
        if (auto* a = findApp(id)) {
            a->result = result;
            a->status = "выполнено";
            addAuditEntry(admin, "APPLICATION_COMPLETE", "Заявление " + to_string(id));
            return true;
        }
        return false;
    }
    
    void addDocument(const Document& d) {
        documents.push_back(d);
        documents.back().id = documents.size();
        documents.back().uploadDate = getTime();
    }
    
    vector<Document> getUserDocs(const string& username) {
        vector<Document> res;
        for (auto& d : documents) if (d.ownerUsername == username) res.push_back(d);
        return res;
    }
    
    bool linkDocToApp(int docId, int appId, const string& username) {
        for (auto& d : documents) {
            if (d.id == docId && d.ownerUsername == username) {
                d.applicationId = appId;
                addAuditEntry(username, "DOCUMENT_LINK", "Документ " + to_string(docId) + " к заявлению " + to_string(appId));
                return true;
            }
        }
        return false;
    }
    
    vector<AuditEntry> getUserAudit(const string& username) {
        vector<AuditEntry> res;
        for (auto& e : auditLog) if (e.username == username) res.push_back(e);
        return res;
    }
    
    vector<AuditEntry> getAllAudit() { return auditLog; }
    
    vector<string> getServices() {
        return {"Справка", "Выписка", "Загранпаспорт", "Смена паспорта", 
                "Регистрация", "Налоговый вычет"};
    }
    
    double getPrice(const string& s) {
        if (s == "Справка") return 200;
        if (s == "Выписка") return 350;
        if (s == "Загранпаспорт") return 5000;
        if (s == "Смена паспорта") return 3500;
        if (s == "Регистрация") return 1000;
        return 0;
    }
};

#endif
