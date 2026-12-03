//
// Read-only diagram of one text block.
//

#include "DiagramPreviewModel.h"

#include <Diagram/Conversion/GeneratedBlockGuard.h>

#include <QCryptographicHash>
#include <QFile>
#include <QFileInfo>
#include <QImageReader>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>

namespace StructuraSystems::Client {

    using Diagram::GeneratedBlockGuard;
    using Diagram::SysMLTextImporter;

    DiagramPreviewModel::DiagramPreviewModel(QObject *parent) :
            QObject(parent),
            Controller(new DiagramController(Model, this)) {
        RebuildTimer.setSingleShot(true);
        RebuildTimer.setInterval(120);
        connect(&RebuildTimer, &QTimer::timeout, this, &DiagramPreviewModel::rebuild);
    }

    DiagramPreviewModel::~DiagramPreviewModel() {
        delete Controller; // listens to Model, which is destroyed before the QObject children
        Controller = nullptr;
    }

    void DiagramPreviewModel::setSource(const QString &source) {
        if (Source == source)
            return;
        Source = source;
        emit sourceChanged();
        Stale = true;
        if (Live)
            RebuildTimer.start();
    }

    void DiagramPreviewModel::setLanguage(const QString &language) {
        if (Language == language)
            return;
        Language = language;
        emit languageChanged();
        Stale = true;
        if (Live)
            RebuildTimer.start();
    }

    void DiagramPreviewModel::setLive(bool live) {
        if (Live == live)
            return;
        Live = live;
        emit liveChanged();
        if (Live && Stale)
            RebuildTimer.start();
    }

    void DiagramPreviewModel::setImageFile(const QString &imageFile) {
        if (ImageFile == imageFile)
            return;
        ImageFile = imageFile;
        emit imageFileChanged();
    }

    QString DiagramPreviewModel::sourceHash() const {
        return QString::fromLatin1(QCryptographicHash::hash((Language + QLatin1Char('\n') + Source).toUtf8(),
                                                            QCryptographicHash::Sha1).toHex());
    }

    bool DiagramPreviewModel::imageCurrent(const QString &look) const {
        if (ImageFile.isEmpty() || !QFileInfo::exists(ImageFile))
            return false;
        QImageReader reader(ImageFile);
        return reader.text(QStringLiteral("StructuraSource")) == sourceHash() &&
               reader.text(QStringLiteral("StructuraLook")) == look;
    }

    QUrl DiagramPreviewModel::imageUrl() const {
        return ImageFile.isEmpty() ? QUrl() : QUrl::fromLocalFile(ImageFile);
    }

    QVariantMap DiagramPreviewModel::imageInfo() const {
        if (ImageFile.isEmpty())
            return {};
        QImageReader reader(ImageFile);
        return {{QStringLiteral("elementCount"), reader.text(QStringLiteral("StructuraElements")).toInt()},
                {QStringLiteral("hiddenCount"), reader.text(QStringLiteral("StructuraHiddenCount")).toInt()},
                {QStringLiteral("hiddenSummary"), reader.text(QStringLiteral("StructuraHiddenSummary"))},
                {QStringLiteral("hiddenDetails"), reader.text(QStringLiteral("StructuraHiddenDetails"))}};
    }

    bool DiagramPreviewModel::saveImage(const QImage &image, const QString &look) {
        if (ImageFile.isEmpty() || image.isNull() || Stale)
            return false;
        QImage stamped = image;
        stamped.setText(QStringLiteral("StructuraSource"), sourceHash());
        stamped.setText(QStringLiteral("StructuraLook"), look);
        stamped.setText(QStringLiteral("StructuraElements"), QString::number(elementCount()));
        stamped.setText(QStringLiteral("StructuraHiddenCount"), QString::number(hiddenCount()));
        stamped.setText(QStringLiteral("StructuraHiddenSummary"), hiddenSummary());
        stamped.setText(QStringLiteral("StructuraHiddenDetails"), hiddenDetails());
        // written as a whole or not at all (an Image may read it meanwhile)
        QSaveFile file(ImageFile);
        if (!file.open(QIODevice::WriteOnly) || !stamped.save(&file, "PNG"))
            return false;
        return file.commit();
    }

    void DiagramPreviewModel::rebuild() {
        RebuildTimer.stop();
        Stale = false;
        SysMLTextImporter::clear(Model);
        std::string text = Source.toStdString();
        // The marker line of a generated block is not content.
        if (const auto code = GeneratedBlockGuard::extractCode(text))
            text = *code;
        Report = SysMLTextImporter::importText(text, Model, Language == QStringLiteral("KerML")
                                                            ? SysMLTextImporter::Dialect::KerML
                                                            : SysMLTextImporter::Dialect::SysML);
        Controller->layoutAll();
        // a block of the diagram editor: the nodes where they were placed there ("// Layout: ..." line)
        const auto layout = QJsonDocument::fromJson(
                QByteArray::fromStdString(GeneratedBlockGuard::extractLayout(Source.toStdString()))).object();
        Controller->restoreLayout(layout.value(QStringLiteral("s")).toObject());
        emit updated();
    }
}
