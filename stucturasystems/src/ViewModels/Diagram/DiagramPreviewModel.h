//
// Read-only diagram of one text block, shown below a SysMLv2/KerML element card:
//     DiagramPreviewModel { source: card.body; language: card.language }
// Imports the text into its own semantic model and lays it out; nothing is ever written back.
// The picture can be kept as PNG next to the document (imageFile): shown instead of importing the text again as long
// as the text is unchanged (its hash is stored in the PNG).
//

#ifndef STRUCTURASYSTEMS_DIAGRAMPREVIEWMODEL_H
#define STRUCTURASYSTEMS_DIAGRAMPREVIEWMODEL_H

#include <QObject>
#include <QString>
#include <QImage>
#include <QTimer>
#include <QUrl>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

#include <Diagram/Conversion/SysMLTextImporter.h>
#include <Diagram/Semantic/SemanticModel.h>

#include "DiagramController.h"

namespace StructuraSystems::Client {

    class DiagramPreviewModel : public QObject {
        Q_OBJECT
        QML_ELEMENT
        Q_PROPERTY(QString source READ source WRITE setSource NOTIFY sourceChanged)
        /// "SysMLv2" or "KerML" (as DocumentModel normalizes it)
        Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY languageChanged)
        Q_PROPERTY(StructuraSystems::Client::DiagramController *controller READ controller CONSTANT)
        Q_PROPERTY(int elementCount READ elementCount NOTIFY updated)
        /// What of the text the diagram does not show, e.g. "constraint ByteRange, function ... (+3 more)".
        Q_PROPERTY(QString hiddenSummary READ hiddenSummary NOTIFY updated)
        Q_PROPERTY(int hiddenCount READ hiddenCount NOTIFY updated)
        /// Every hidden construct with its line number (tooltip).
        Q_PROPERTY(QString hiddenDetails READ hiddenDetails NOTIFY updated)
        /// False: the text is not imported (the stored picture is shown); set to true to import it.
        Q_PROPERTY(bool live READ live WRITE setLive NOTIFY liveChanged)
        /// Path of the PNG of this diagram, empty = none is kept.
        Q_PROPERTY(QString imageFile READ imageFile WRITE setImageFile NOTIFY imageFileChanged)

    public:
        explicit DiagramPreviewModel(QObject *parent = nullptr);
        ~DiagramPreviewModel() override;

        [[nodiscard]] QString source() const { return Source; }
        void setSource(const QString &source);
        [[nodiscard]] QString language() const { return Language; }
        void setLanguage(const QString &language);
        [[nodiscard]] DiagramController *controller() const { return Controller; }
        [[nodiscard]] int elementCount() const { return int(Model.elementCount()); }
        [[nodiscard]] QString hiddenSummary() const { return QString::fromStdString(Report.summary()); }
        [[nodiscard]] int hiddenCount() const { return int(Report.SkippedConstructs.size() + Report.Comments); }
        [[nodiscard]] QString hiddenDetails() const { return QString::fromStdString(Report.details()); }

        [[nodiscard]] bool live() const { return Live; }
        void setLive(bool live);
        [[nodiscard]] QString imageFile() const { return ImageFile; }
        void setImageFile(const QString &imageFile);

        /// Imports the text now (normally done shortly after a change of source or language).
        void rebuild();

        /**
         * The PNG at imageFile was made from the current text in this look (theme): it can be shown instead of the diagram.
         * @param look any text that changes with the colours (e.g. the background colour)
         */
        Q_INVOKABLE bool imageCurrent(const QString &look) const;
        /// file: URL of imageFile (for an Image).
        Q_INVOKABLE QUrl imageUrl() const;
        /// What the stored picture does not show: {elementCount, hiddenCount, hiddenSummary, hiddenDetails}.
        Q_INVOKABLE QVariantMap imageInfo() const;
        /// Stores the picture at imageFile, with the hash of the text, the look and what it does not show.
        Q_INVOKABLE bool saveImage(const QImage &image, const QString &look);
        /// The hash of language and text stored in the picture.
        [[nodiscard]] QString sourceHash() const;

    signals:
        void sourceChanged();
        void languageChanged();
        void updated();
        void liveChanged();
        void imageFileChanged();

    private:
        Diagram::SemanticModel Model;
        Diagram::ImportReport Report;
        DiagramController *Controller = nullptr; ///< child, deleted explicitly before Model
        QString Source;
        QString Language = QStringLiteral("SysMLv2");
        QTimer RebuildTimer;
        bool Live = true;
        bool Stale = true; ///< the text changed while not live
        QString ImageFile;
    };
}

#endif //STRUCTURASYSTEMS_DIAGRAMPREVIEWMODEL_H
