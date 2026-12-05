#ifndef DATABASEMANAGER_HPP
#define DATABASEMANAGER_HPP

#include <QDebug>
#include <QRandomGenerator>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QString>
#include <utility>

//  Premium Apple-Style Clean Cargo Struct
struct UserCredentials {
    QString username;
    QString pin;
};

class DatabaseManager {
public:
    DatabaseManager(QString connection_type = "QSQLITE", QString connection_name = "jems_users.db");

    QString getLastError();
    bool insertUser(const QString& f_username, const QString& f_pin, const QString& f_ipAddress);
    bool deleteUser(const QString& f_username);
    bool updateUser(const QString& f_target_user, const QString& f_coloum_name, const QString& f_target_value);

    inline QString getUserTable() const;
    void setUserTable(QString table_name = "users");

    // Core Engine function to provision atomic temporary guest variables
    UserCredentials autoGeneratGuestAccount();

private:
    QSqlDatabase m_database;
    QString m_connection_type;
    QString m_connection_name;
    QSqlError m_sqlError;
    QString m_usertable;
    QString m_lastErrorMsg;

    void l_init_db_connection();
    void l_init_schema();
    bool checkUserExists(QString f_username);

    static std::pair<QString, QString> getUniqueUserDetailed(void);
    static int getRandomNo(long long int start = 1000, long long int end = 10000);
};

#endif // DATABASEMANAGER_HPP