#include "presentation.h"

int main() {
    DataAccess db;
    
    AccessManager authMgr(&db);
    ProfileManager profileMgr(&db);
    FileManager fileMgr(&db);
    RequestManager reqMgr(&db);
    AuditManager auditMgr(&db);
    
    auth = &authMgr;
    profile = &profileMgr;
    files = &fileMgr;
    requests = &reqMgr;
    audit = &auditMgr;
    
    cout << "\nТЕСТОВЫЕ АККАУНТЫ:\n";
    cout << "admin / admin123 (администратор)\n";
    cout << "user / user123 (пользователь)\n\n";
    
    showMainMenu();
    return 0;
}
