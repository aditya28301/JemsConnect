#include "../header/WebServerManager.hpp"
#include "../../Database/header/DatabaseManager.hpp" // Adjust path to resolve the explicit dependency link

/****************************************************************
 * AUTHOR  : Aditya Darekar                                     *
 * GOAL    : Default Constructor forwarding references cleanly  *
 ****************************************************************/
webServerManager::webServerManager(DatabaseManager& db_ptr, QObject* parent)
    : webServerManager(db_ptr, 8080, parent) // Fixed: Database pointer safely forwarded to designated engine
{
}

/****************************************************************
 * AUTHOR  : Aditya Darekar                                     *
 * GOAL    : Custom Constructor - Destined Initializer System   *
 ****************************************************************/
webServerManager::webServerManager(DatabaseManager& db_ptr, uint16_t f_custom_port, QObject* parent)
    : QObject(parent)
    , m_server(nullptr)
    , m_virtualFile(nullptr)
    , m_serverPort(f_custom_port)
    , m_db_ptr(&db_ptr) // Clean allocation mapping address of target object
{
    create_listening_guard();
    setup_wire(); // Step 2: Wire the event triggers BEFORE spinning up hardware slots
    init_connection(); // Step 3: Start listening on the designated network interface
}

void webServerManager::create_listening_guard()
{
    this->m_server = new QTcpServer(this);
    qDebug() << "[CoreNetwork]: Listening guard allocated on Heap Subsystem.";
}

void webServerManager::setup_wire()
{
    QObject::connect(this->m_server, &QTcpServer::newConnection,
        this, &webServerManager::onResponseToConnnection);
    qDebug() << "[CoreNetwork]: Asynchronous event loop signals wired successfully.";
}

bool webServerManager::init_connection()
{
    bool status = this->m_server->listen(QHostAddress::Any, this->m_serverPort);

    if (status) {
        qDebug() << "[CoreNetwork]: Server successfully bound and listening on Port:" << this->m_serverPort;
    } else {
        qDebug() << "[CoreNetwork]: Critical Error. Port allocation failed for Port:" << this->m_serverPort;
    }
    return status;
}

/****************************************************************
 * AUTHOR  : Aditya Darekar                                     *
 * GOAL    : Execute the atomic handshake loop and data delivery*
 ****************************************************************/
void webServerManager::onResponseToConnnection()
{
    m_virtualFile = this->m_server->nextPendingConnection();

    if (m_virtualFile) {
        qDebug() << "[CoreNetwork]: Handshake success. Virtual File Descriptor mapped to Client Socket.";

        // 🌟 Phase 3 Climax Execution: Thread-Safe Stack Frame Data Isolation
        UserCredentials client = m_db_ptr->autoGeneratGuestAccount();

        // Extract connection IP details and insert directly into SQLite Vault
        QString clientIp = m_virtualFile->peerAddress().toString();
        m_db_ptr->insertUser(client.username, client.pin, clientIp);

        // Crafting strict HTTP/1.1 response stream layout
        QString responseHtml = QString(
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Connection: close\r\n"
            "\r\n"
            "<html>"
            "<body style='background-color: #18181B; color: #4ADE80; font-family: monospace; text-align: center; padding-top: 50px;'>"
            "   <h1> JemsConnect Vault Provisioning</h1>"
            "   <p style='color: white;'>Your automated guest credentials have been committed successfully.</p>"
            "   <hr style='border-color: #27272A; width: 40%; margin: 20px auto;' />"
            "   <h2 style='color: #38BDF8;'>Username: %1</h2>"
            "   <h2 style='color: #FBBF24;'>Security PIN: %2</h2>"
            "</body>"
            "</html>")
                                   .arg(client.username)
                                   .arg(client.pin);

        // Push data down the raw physical pipe stream
        m_virtualFile->write(responseHtml.toUtf8());
        m_virtualFile->flush();
        m_virtualFile->disconnectFromHost(); // Clean TCP session teardown

    } else {
        qDebug() << "[CoreNetwork]: Inbound connection handshake failure.";
    }
}