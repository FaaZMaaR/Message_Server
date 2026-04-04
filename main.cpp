#include <QCoreApplication>
#include "controller/controller.h"
#include "settings/settings.h"
#include "parsers/chat_abonent_register.h"
#include "parsers/chat_operators_factory.h"

QtMessageHandler messageHandler = nullptr;
QString logFileName;
int logFileSize = 0;

void logToFile(QtMsgType type, const QMessageLogContext& context, const QString& msg){
    QString message = qFormatLogMessage(type, context, msg);
    
    static FILE* f = fopen(logFileName.toStdString().c_str(), "a");

    fseek(f, 0, SEEK_END);
    if(ftell(f) > logFileSize * 1024 * 1024){
        fclose(f);
        f = fopen(logFileName.toStdString().c_str(), "w");
    }
    else{
        fclose(f);
        f = fopen(logFileName.toStdString().c_str(), "a");
    }

    fprintf(f, "%s\n", qPrintable(message));
    fflush(f);

    if(messageHandler){
        messageHandler(type, context, msg);
    }
}

int main(int argc, char** argv){
    qSetMessagePattern("[%{time h:mm:ss.zzz}] "
        "[%{if-debug}Debug%{endif}%{if-info}Info%{endif}%{if-warning}Warning%{endif}%{if-critical}Critical%{endif}%{if-fatal}Fatal%{endif}] "
        "%{file}:%{line} - %{message}");

    Settings settings("settings.json");
    if(!settings.isValid()){
        qCritical() << "settings.json is damaged or not exists";
        exit(1);
    }

    logFileName = settings.getStringValue("logFileName");
    logFileSize = settings.getIntValue("logFileSize");

    if(settings.getBoolValue("logToFile")){
        messageHandler = qInstallMessageHandler(logToFile);
    }    

    QCoreApplication app(argc, argv);

    ChatAbonentRegister abonentRegister;
    ChatOperatorsFactory operatorsFactory(settings.getIntValue("queueSize"));

    Controller controller(settings.getIntValue("port"), &abonentRegister, &operatorsFactory);
    controller.start();

    app.exec();
}