#include <QApplication>
#include <QDebug>
#include <QStringList>

#include <getopt.h>

#include "NDLCom/representation_mapper.h"
#include "representations/representation.h"
#include "representations/names.h"

#include "exporter.h"

void printHelp()
{
    printf("exporter: horny piece of software\n");
    printf("usage:\n");
    printf("\t-f - protolog-file to open for export\n");
    printf("\t-e - string naming a representation type to export, can be given multiple times\n");
    printf("\t-a - export all known representations\n");
    printf("\n");
}

int main(int argc, char *argv[])
{
    /* if we don't have QWidgets anymore (RepresentationMapper) we could use QCoreApplication */
    QApplication a(argc, argv);

    /* here we save each representations type which shall be exported */
    QStringList exportList;
    /* informations about the input file. usefull! */
    QFileInfo inputFile;

    /* parsing cmdline */
    int c;
    while ((c = getopt (argc, argv, "af:e:")) != -1) {
        switch (c) {
            case 'a':
                for (int i = 1; i < 255; i++)
                {
                    if (representationsNamesGetRepresentationName(i)!=0)
                    {
                        exportList << QString(representationsNamesGetRepresentationName(i));
                        qDebug() << "exporting type" << QString(representationsNamesGetRepresentationName(i));
                    }
                }
                break;
            case 'e':
                exportList << QString(optarg);
                qDebug() << "exporting type " << QString(optarg);
                break;
            case 'f':
                inputFile.setFile(optarg);
                if (inputFile.suffix()!="protolog")
                    qWarning() << "importing from non-protolog extensions... sure?";
                qDebug() << "importing from" << inputFile.absoluteFilePath();
                break;
            case '?':
                printHelp();
                return 0;
                break;
            default:
                return 0;
        }
    }
    if (optind < argc) {
        printf("non-supported cmdline arguments detected...\n");
    }

    /* be nice if someone forgots the unavoidable: point him to the right direction */ 
    if (inputFile.absoluteFilePath().isEmpty())
    {
        printHelp();
        return 0;
    }

    /* double check if we got a correct filepath for incoming data */
    if (!inputFile.isReadable())
    {
        qCritical() << "can't import," << inputFile.absoluteFilePath() << "not readable";
        return 0;
    }

    /* here we load the protolog file into a QObject */
    ImportFromFile* pImporter = new ImportFromFile(&a,inputFile.absoluteFilePath());

    /* this will be the translating unit for all packages of the loaded protolog file */
    NDLCom::RepresentationMapper* pMapper = new NDLCom::RepresentationMapper();//no this pointer... will not be cleanly deleted
    /* we connect the packages popping out of the importer to the mapper */
    a.connect(pImporter, SIGNAL(exportMessage(const ::NDLCom::Message&)), pMapper, SLOT(slot_rxMessage(const ::NDLCom::Message&)));

    /* setup all sinks for the selected exports */
    for (int i = 0; i < exportList.size(); ++i)
    {
        /* for each demanded representations format, we create a resulting file to export to: */
        QString exportFilename = inputFile.absolutePath()
                                +QString("/")
                                +inputFile.baseName()
                                +QString("_")
                                +exportList.at(i)
                                +QString(".m");
        /* giving the filename to export to and which type of representations we wanne export into
         * this file */
        ExportToFile* exporter = new ExportToFile(&a,exportFilename,exportList.at(i));
        /* and connect the formatted strings coming from the mapper to the exporter */
        a.connect(pMapper, SIGNAL(exportString(const QString, const QString)), exporter, SLOT(addLine(const QString, const QString)));
    }

    /* quitting after complete file is processed */
    a.connect(pImporter, SIGNAL(finished()), &a, SLOT(quit()));

    /* let's go! */
    return a.exec();
}

/* runs through complete protologfile and emits each telegram */
ImportFromFile::ImportFromFile(QObject* parent, QString filename) : QObject(parent)
{
    mpProtoLog = new ProtoLog;
    mpProtoLog->open(filename.toStdString().c_str());

    /* this is a timer which fires when the exec-loop is idle -- so after each Message was
     * processed, the nxet one is read */
    mpTimer = new QTimer(this);
    mpTimer->start(0);
    connect(mpTimer, SIGNAL(timeout()), this, SLOT(readNextLine()));
}
ImportFromFile::~ImportFromFile()
{
    delete mpProtoLog;
}
void ImportFromFile::readNextLine()
{
    static int index = 0;
    ProtoLog::EntryInfo entry;
    char data[4096];

    /* get one entry of a protolog file */
    int ret = mpProtoLog->getPacketAtIndex(index++, &entry, data, 4096 );
    /* recreate NDLCom::Message and emit it */
    NDLCom::Message msg(entry.time, entry.header, data);
    /* they will go to the RepresentationsMapper, which translates them (unter anderem) to nicely
     * formatted strings these are emitted by RepresentationsMapper as a signal, which are received
     * by the each ExportToFile Object, as created before */
    emit exportMessage(msg);
    /* this leads to the situation, where each ExportToFile get all exportString() signals from the
     * RepresentationsMapper. Each ExportToFile has to decide what to do with that. */
    if (ret !=0)
        emit finished();
}

/* little filehandling wrapper which selectively print lines given a certain representation */
ExportToFile::ExportToFile(QObject* parent, QString filename, QString representationFilter) : QObject(parent)
{
    mRepresentationFilter = representationFilter;
    mpFile = new QFile(filename);

    if (mpFile->open(QFile::WriteOnly | QFile::Truncate))
    {
        mpStream = new QTextStream(mpFile);
        qDebug() << "ExportToFile created" << filename;
    }
    else
    {
        qCritical() << "ExportToFile could not open " << filename;
    }
    *mpStream << "% " << filename << "\n";
}
ExportToFile::~ExportToFile()
{
    mpStream->flush();
    mpFile->close();
    delete mpFile;
    delete mpStream;
}
void ExportToFile::addLine(QString representationFilter, QString string)
{
    /* only adding certain specific line to the logfile */
    if (mRepresentationFilter == representationFilter)
        *mpStream << string;
}
