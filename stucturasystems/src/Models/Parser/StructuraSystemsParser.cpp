//
// Created by Moritz Herzog on 22.04.25.
//

#include "StructuraSystemsParser.h"
#include "Markdown/MarkdownParser.h"
#include <QString>
#ifndef WIN32
#include <md4c.h>
#endif
#include <algorithm>
#include <stdexcept>
#include <QFile>
#include <QRegularExpression>
#include <QTextStream>
#include <kerml/root/annotations/TextualRepresentation.h>

namespace StructuraSystems::Client {
    StructuraSystemsParser::StructuraSystemsParser() {

    }

    StructuraSystemsParser::~StructuraSystemsParser() {

    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> StructuraSystemsParser::readFile(QString filePath) {
        if(filePath.contains(".md"))
            return readMarkdownFile(filePath);

        if(filePath.contains(".kerml"))
            return readKerMLFile(filePath);

        if(filePath.contains(".xml"))
            return readXmlFile(filePath);

        if(filePath.contains(".json"))
            return readJsonFile(filePath);

        if(filePath.contains(".sysml") || filePath.contains(".sml"))
            return readSysMLv2File(filePath);

        throw std::runtime_error("No Valid Filepath.");
    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> StructuraSystemsParser::readMarkdownFile(QString filePath) {
        MarkdownParser parser;
        parser.parseMarkdownFile(filePath);
        return parser.getElementsOfProject();
    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> StructuraSystemsParser::readXmlFile(QString ) {

        return std::vector<std::shared_ptr<KerML::Entities::Element>>();
    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> StructuraSystemsParser::readSysMLv2File(QString filePath) {
        QFile file = QFile(filePath);
        [[maybe_unused]] auto result = file.open(QIODevice::ReadOnly);
        QByteArray array = file.readAll();
        file.close();
        std::string body = QString(array.data()).toStdString();

        std::shared_ptr<KerML::Entities::TextualRepresentation> element = std::make_shared<KerML::Entities::TextualRepresentation>();
        element->setLanguage("SysMLv2");
        element->setBody(body);
        return {element};
    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> StructuraSystemsParser::readKerMLFile(QString filePath) {
        QFile file = QFile(filePath);
        [[maybe_unused]] auto result = file.open(QIODevice::ReadOnly);
        QByteArray array = file.readAll();
        file.close();
        std::string body = QString(array.data()).toStdString();

        std::shared_ptr<KerML::Entities::TextualRepresentation> element = std::make_shared<KerML::Entities::TextualRepresentation>();
        element->setLanguage("KerML");
        element->setBody(body);
        return {element};
    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> StructuraSystemsParser::readJsonFile(QString ) {
        return std::vector<std::shared_ptr<KerML::Entities::Element>>();
    }

    void StructuraSystemsParser::writeFile(QString filePath,
                                           std::vector<std::shared_ptr<KerML::Entities::Element>> elements) {
        if(filePath.contains(".md"))
            writeMarkdownFile(filePath, elements);

        if(filePath.contains(".kerml"))
            writeKerMLFile(filePath, elements);

        if(filePath.contains(".xml"))
            writeXmlFile(filePath, elements);

        if(filePath.contains(".json"))
            writeJsonFile(filePath, elements);

        if(filePath.contains(".sysml") || filePath.contains(".sml"))
            writeSysMLv2File(filePath, elements);

    }

    void StructuraSystemsParser::writeJsonFile(QString ,
                                               std::vector<std::shared_ptr<KerML::Entities::Element>> ) {

    }

    void StructuraSystemsParser::writeXmlFile(QString , std::vector<std::shared_ptr<KerML::Entities::Element>> ) {

    }

    void StructuraSystemsParser::writeKerMLFile(QString filePath,
                                                std::vector<std::shared_ptr<KerML::Entities::Element>> elements) {

        QFile file;
        file.setFileName(filePath);
        if (file.open(QIODevice::ReadWrite)) {
             QTextStream stream(&file);
             for(const auto & elem : elements) {
                 if (std::dynamic_pointer_cast<KerML::Entities::TextualRepresentation>(elem) != nullptr) {
                     QString value = QString::fromStdString(std::dynamic_pointer_cast<KerML::Entities::TextualRepresentation>(elem)->body());
                     stream << value << "\r\n";
                 }
             }
        }
        file.flush();
        file.close();
    }

    void StructuraSystemsParser::writeSysMLv2File(QString filePath,
                                                  std::vector<std::shared_ptr<KerML::Entities::Element>> elements) {
        QFile file;
        file.setFileName(filePath);
        if (file.open(QIODevice::ReadWrite)) {
            QTextStream stream(&file);
            for (const auto& elem : elements) {
                if (std::dynamic_pointer_cast<KerML::Entities::TextualRepresentation>(elem) != nullptr) {
                    QString value = QString::fromStdString(std::dynamic_pointer_cast<KerML::Entities::TextualRepresentation>(elem)->body());
                    stream << value << "\r\n";
                }
            }
        }
        file.flush();
        file.close();
    }

    void StructuraSystemsParser::writeMarkdownFile(QString filePath,
                                                   std::vector<std::shared_ptr<KerML::Entities::Element>> elements) {
        QFile file;
        file.setFileName(filePath);
        if (file.open(QIODevice::ReadWrite)) {
            QTextStream stream(&file);
            for (const auto& elem : elements) {
                if (std::dynamic_pointer_cast<KerML::Entities::TextualRepresentation>(elem) != nullptr) {
                    if (std::dynamic_pointer_cast<KerML::Entities::TextualRepresentation>(elem)->language()=="Markdown")
                    {
                        QString value = QString::fromStdString(std::dynamic_pointer_cast<KerML::Entities::TextualRepresentation>(elem)->body());
                        stream << value << "\r\n";
                    }else
                    {
                        QString value = QString::fromStdString(std::dynamic_pointer_cast<KerML::Entities::TextualRepresentation>(elem)->body());
                        QString language = QString::fromStdString(std::dynamic_pointer_cast<KerML::Entities::TextualRepresentation>(elem)->language());
                        if (language.startsWith("mermaid", Qt::CaseInsensitive)) {
                            // Loading and saving must not change the diagram: the text read from a fence ends with a line
                            // break, which is not written twice, and the fence is longer than any fence inside the text.
                            static const QRegularExpression fences(QStringLiteral("^ {0,3}(`{3,})"),
                                                                   QRegularExpression::MultilineOption);
                            qsizetype length = 3;
                            for (auto match = fences.globalMatch(value); match.hasNext();)
                                length = std::max(length, match.next().capturedLength(1) + 1);
                            const QString fence(length, QLatin1Char('`'));
                            stream << fence << " " << language << "\r\n" << value
                                   << (value.isEmpty() || value.endsWith(QLatin1Char('\n')) ? "" : "\r\n") << fence << " \r\n";
                        } else {
                            stream << "``` "<< language << "\r\n" << value << "\r\n" << "``` \r\n";
                        }
                    }
                }
            }
        }
        file.flush();
        file.close();
    }

} // StructuraSystems::Client