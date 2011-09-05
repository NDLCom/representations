#ifndef EXPORTER_H
#define EXPORTER_H

#include <QTimer>
#include <QFileInfo>
#include <QTextStream>
#include <QString>
#include <QFile>

#include "time.h"

#include "NDLCom/message.h"
#include "protolog/protolog.h"

/* little wrapper class, which accepts a QString in a SLOT, and appends it to a file in the
 * filesystem */
class ExportToFile : public QObject
{
    Q_OBJECT;
    public:
        ExportToFile(QObject* parent=0,QString filename="",QString representationFilter="");
        ~ExportToFile();
    public slots:
        void addLine(QString, QString);
    private:
        QString mRepresentationFilter;
        QTextStream* mpStream;
        QFile* mpFile;
};

/* read a protolog file and emits each single entry as a NDLCom::Message */
class ImportFromFile : public QObject
{
    Q_OBJECT;
    public:
        ImportFromFile(QObject* parent=0,QString filename="");
        ~ImportFromFile();
        void setBegin(unsigned int beg);
        void setLength(unsigned int end);
    signals:
        void exportMessage(const ::NDLCom::Message&);
    signals:
        void finished();
    public slots:
        void readNextLine();
    private:
        QTimer* mpTimer;
        ProtoLog* mpProtoLog;
        struct timespec mExportWindowBegin;
        struct timespec mExportWindowEnd;
};


#endif /*EXPORTER_H*/
