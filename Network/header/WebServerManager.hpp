#ifndef WEBSERVERMANAGER_HPP
#define WEBSERVERMANAGER_HPP

#include <QObject>
#include <QtNetwork/QTcpServer>
#include <QtNetwork/QTcpSocket>
#include <cstdint>

// Forward Declarations aligned with clean compilation limits
struct UserCredentials;
class DatabaseManager;

class webServerManager : public QObject {
    Q_OBJECT

public:
    // Fixed: Explicit Dependency Injection reference mapping
    explicit webServerManager(DatabaseManager& f_db_instance, QObject* parent = nullptr);
    explicit webServerManager(DatabaseManager& f_db_instance, uint16_t f_custom_port, QObject* parent = nullptr);

    void setup_wire();

private:
    QTcpServer* m_server;
    QTcpSocket* m_virtualFile; // The Unix-style communication pipe
    uint16_t m_serverPort;
    DatabaseManager* m_db_ptr;

    void create_listening_guard();
    bool init_connection();

private slots:
    void onResponseToConnnection();
};

#endif // WEBSERVERMANAGER_HPP