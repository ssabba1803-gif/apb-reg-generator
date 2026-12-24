#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "backend/AppController.h"

int main(int argc, char** argv) {
  QGuiApplication app(argc, argv);
  QCoreApplication::setOrganizationName("SolSol");
  QCoreApplication::setApplicationName("ApbRegGenerator");
  AppController controller;
  QQmlApplicationEngine engine;
  engine.rootContext()->setContextProperty("app", &controller);
  engine.loadFromModule("ApbApp", "Main");
  if (engine.rootObjects().isEmpty()) { return 1; }
  return app.exec();
}
