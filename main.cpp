#include "Database/header/DatabaseManager.hpp"
#include "Network/header/WebServerManager.hpp"
#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    // 1. Core Data Factory Initialization
    DatabaseManager conn;

    // 2. Network Engine Ignition via Explicit Dependency Injection
    webServerManager server(conn);

    return app.exec();
}