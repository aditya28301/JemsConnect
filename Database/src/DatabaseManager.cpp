#include "../header/DatabaseManager.hpp"

/****************************************************************
 * AUTHOR  : Aditya Darekar                                     *
 * GOAL    : Initialize DatabaseManager and set up the database *
 ****************************************************************/
DatabaseManager::DatabaseManager(QString f_connection_type, QString f_connection_name)
    : m_connection_type(f_connection_type)
    , m_connection_name(f_connection_name)
    , m_usertable("users") // Fixed: Set table state BEFORE running the schema query!
{
    l_init_db_connection();
    l_init_schema();
}

void DatabaseManager::l_init_db_connection()
{
    this->m_database = QSqlDatabase::addDatabase(m_connection_type);
    this->m_database.setDatabaseName(m_connection_name);

    if (!this->m_database.open()) {
        this->m_sqlError = this->m_database.lastError();
        qDebug() << "❌ Connection failed!\n"
                 << this->getLastError();
    } else {
        qDebug() << "✅ Connection success";
    }
}

void DatabaseManager::l_init_schema()
{
    QString l_table_schema = QString("CREATE TABLE IF NOT EXISTS %1 "
                                     "( id INTEGER PRIMARY KEY AUTOINCREMENT, "
                                     "  username VARCHAR(50) UNIQUE NOT NULL, "
                                     "  pin TEXT NOT NULL CHECK(pin GLOB '[0-9][0-9][0-9][0-9]'),"
                                     "  ip_address TEXT UNIQUE, "
                                     "  is_blocked BOOLEAN DEFAULT 0, "
                                     "  can_read BOOLEAN DEFAULT 1, "
                                     "  can_upload BOOLEAN DEFAULT 1 )")
                                 .arg(getUserTable());

    QSqlQuery query(m_database);

    if (query.exec(l_table_schema)) {
        qDebug() << "✅ Schema initiated successfully for table:" << getUserTable();
    } else {
        qDebug() << "❌ Schema failed:" << query.lastError().text();
    }
}

QString DatabaseManager::getLastError()
{
    return m_sqlError.text();
}

/****************************************************************
 * AUTHOR  : Aditya Darekar                                     *
 * GOAL    : Generate a unique Guest account avoiding collision *
 ****************************************************************/
UserCredentials DatabaseManager::autoGeneratGuestAccount()
{
    std::pair<QString, QString> r_unique_userData;
    QString l_username;
    QString l_pin;
    bool b_isUnique = false;

    do {
        b_isUnique = true;
        r_unique_userData = DatabaseManager::getUniqueUserDetailed();

        l_username = r_unique_userData.first;
        l_pin = r_unique_userData.second;

        if (checkUserExists(l_username)) {
            b_isUnique = false;
            qDebug() << "⚠️ User already exists inside SQLite index. Retrying collision loop...";
        }
    } while (!b_isUnique);

    // Dynamic clean packaging onto local stack memory
    UserCredentials user = { l_username, l_pin };
    return user;
}

bool DatabaseManager::insertUser(const QString& f_username, const QString& f_pin, const QString& f_ipAddress)
{
    QSqlQuery query(this->m_database);

    // Fixed: Strict standard ANSI SQL insert statement structure
    QString l_db_query = QString("INSERT INTO %1 (username, pin, ip_address) "
                                 "VALUES (:username, :pin, :ip)")
                             .arg(getUserTable());

    query.prepare(l_db_query);
    query.bindValue(":username", f_username);
    query.bindValue(":pin", f_pin);
    query.bindValue(":ip", f_ipAddress);

    if (!query.exec()) {
        QString error = query.lastError().text();
        this->m_lastErrorMsg = error;
        qDebug() << "❌ Failed insert operation. Error:" << error;
        return false;
    }

    qDebug() << "✅ SUCCESS insert operation into table:" << getUserTable();
    return true;
}

bool DatabaseManager::deleteUser(const QString& f_username)
{
    QSqlQuery query(this->m_database);
    QString l_db_query = QString("DELETE FROM %1 WHERE username = :target_username").arg(getUserTable());

    query.prepare(l_db_query);
    query.bindValue(":target_username", f_username);

    if (!query.exec()) {
        QString error = query.lastError().text();
        m_lastErrorMsg = error;
        qDebug() << "❌ FAILED Delete Operation. Error:" << error;
        return false;
    }

    qDebug() << "✅ SUCCESS Delete Operation completed.";
    return true;
}

bool DatabaseManager::updateUser(const QString& f_target_user, const QString& f_coloum_name, const QString& f_target_value)
{
    QSqlQuery query(this->m_database);
    QString l_db_query = QString("UPDATE %1 SET %2 = :target_value WHERE username = :target_user")
                             .arg(getUserTable(), f_coloum_name);

    query.prepare(l_db_query);
    query.bindValue(":target_value", f_target_value);
    query.bindValue(":target_user", f_target_user);

    if (!query.exec()) {
        QString error = query.lastError().text();
        m_lastErrorMsg = error;
        qDebug() << "❌ FAILED Update operation. Error:" << error;
        return false;
    }

    qDebug() << "✅ SUCCESS Update operation completed.";
    return true;
}

QString DatabaseManager::getUserTable() const
{
    return this->m_usertable;
}

void DatabaseManager::setUserTable(QString table_name)
{
    this->m_usertable = table_name;
}

bool DatabaseManager::checkUserExists(QString f_username)
{
    QSqlQuery query(this->m_database);
    query.prepare(QString("SELECT username FROM %1 WHERE username = :Value").arg(getUserTable()));
    query.bindValue(":Value", f_username);

    if (query.exec()) {
        if (query.next()) {
            return true;
        }
    }
    return false;
}

std::pair<QString, QString> DatabaseManager::getUniqueUserDetailed()
{
    static unsigned int s_user_count = 0;
    s_user_count++;

    QString userData = QString("User_%1").arg(s_user_count);
    QString uniquePin = QString::number(getRandomNo());

    return std::make_pair(userData, uniquePin);
}

int DatabaseManager::getRandomNo(long long int start, long long int end)
{
    return (QRandomGenerator::global()->bounded(start, end));
}