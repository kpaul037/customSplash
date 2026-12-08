#include "splashgenerator.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTextStream>

SplashGenerator::SplashGenerator(QObject *parent)
    : QObject(parent)
{
}

QString SplashGenerator::sanitizePackageSlug(const QString &rawName)
{
    QString lower = rawName.trimmed().toLower();
    lower.replace(QRegularExpression(QStringLiteral("[^a-z0-9]+")), QStringLiteral("-"));
    lower.remove(QRegularExpression(QStringLiteral("^-+|-+$")));
    return lower;
}

// Checks whether QUrl passed in is a local filepath; if not, return empty QString.
// Note that it resolves relative filepaths to {} right now.
QString SplashGenerator::normalizeLocalPath(const QUrl &url)
{
    if (!url.isValid()) {
        return {};
    }
    if (url.isLocalFile()) {
        return url.toLocalFile();   // Convert file:// URL into raw absolute filepath
    }
    const QString raw = url.toString();
    if (raw.startsWith(QStringLiteral("/"))) {
        return raw;
    }
    return {};
}

// Updates the status message and error flag
void SplashGenerator::setStatus(const QString &message, bool isError)
{
    if (m_statusMessage != message) {
        m_statusMessage = message;
        Q_EMIT statusMessageChanged();
    }
    if (m_lastError != isError) {
        m_lastError = isError;
        Q_EMIT lastErrorChanged();
    }
}

bool SplashGenerator::writeMetadataJson(const QString &packageDir,
                                        const QString &pluginId,
                                        const QString &title) const
{
    QJsonObject kplugin;
    kplugin.insert(QStringLiteral("Id"), pluginId);
    kplugin.insert(QStringLiteral("Name"), title);
    kplugin.insert(QStringLiteral("Description"), QStringLiteral("Custom Plasma splash screen created with customSplash."));

    QJsonObject root;
    root.insert(QStringLiteral("KPlugin"), kplugin);
    root.insert(QStringLiteral("KPackageStructure"), QStringLiteral("Plasma/LookAndFeel"));

    QFile file(QDir(packageDir).filePath(QStringLiteral("metadata.json")));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    return true;
}

bool SplashGenerator::writeSplashQml(const QString &packageDir, const QString &mediaFileName) const
{
    const QString splashQmlPath = QDir(packageDir)
                                      .filePath(QStringLiteral("contents/splash/Splash.qml"));

    QFile file(splashQmlPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    out << "import QtQuick\n\n"
        << "Rectangle {\n"
        << "    id: root\n"
        << "    color: \"#0b0d12\"\n\n"
        << "    AnimatedImage {\n"
        << "        anchors.centerIn: parent\n"
        << "        source: \"" << mediaFileName << "\"\n"
        << "        fillMode: Image.PreserveAspectFit\n"
        << "        playing: true\n"
        << "    }\n"
        << "}\n";
    return true;
}

bool SplashGenerator::createSplashPackage(const QString &rawName,
                                          const QUrl &mediaUrl,
                                          const QString &themeTitle)
{

    // Sanitize raw name passed in for custom splash screen
    const QString slug = sanitizePackageSlug(rawName);
    if (slug.isEmpty()) {
        setStatus(QStringLiteral("Enter a valid splash screen name."), true);
        return false;
    }

    // Normalize source filepath for image / video for splash screen
    const QString sourceMediaPath = normalizeLocalPath(mediaUrl);
    QFileInfo sourceInfo(sourceMediaPath);
    if (sourceMediaPath.isEmpty() || !sourceInfo.exists() || !sourceInfo.isFile()) {
        setStatus(QStringLiteral("Select a valid local image or GIF file."), true);
        return false;
    }

    static const QStringList allowedExtensions = {
        QStringLiteral("png"),
        QStringLiteral("jpg"),
        QStringLiteral("jpeg"),
        QStringLiteral("gif"),
        QStringLiteral("webp")
    };
    const QString ext = sourceInfo.suffix().toLower();
    if (!allowedExtensions.contains(ext)) {
        setStatus(QStringLiteral("Unsupported media format '.%1'.").arg(ext), true);
        return false;
    }

    // Resolve user's generic data directory, which is typically ~/.local/share on Linux.
    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
    if (dataDir.isEmpty()) {
        setStatus(QStringLiteral("Could not resolve ~/.local/share."), true);
        return false;
    }

    // Build splash screen package name and directory
    const QString pluginId = QStringLiteral("com.%1.splash").arg(slug);
    const QString packageDir = QDir(dataDir)
                                  .filePath(QStringLiteral("plasma/look-and-feel/%1").arg(pluginId));

    QDir dir;
    if (!dir.mkpath(QDir(packageDir).filePath(QStringLiteral("contents/previews"))) ||
        !dir.mkpath(QDir(packageDir).filePath(QStringLiteral("contents/splash")))) {
        setStatus(QStringLiteral("Failed to create look-and-feel directories."), true);
        return false;
    }

    // Build destination media path for image / video for splash screen.
    const QString destMediaName = QStringLiteral("media.%1").arg(ext);
    const QString destMediaPath = QDir(packageDir)
                                      .filePath(QStringLiteral("contents/splash/%1").arg(destMediaName));

    if (QFile::exists(destMediaPath) && !QFile::remove(destMediaPath)) {
        setStatus(QStringLiteral("Could not replace existing media file in package."), true);
        return false;
    }

    if (!QFile::copy(sourceMediaPath, destMediaPath)) {
        setStatus(QStringLiteral("Failed to copy media asset into splash package."), true);
        return false;
    }

    const QString displayTitle = themeTitle.trimmed().isEmpty() ? rawName.trimmed() : themeTitle.trimmed();
    if (!writeMetadataJson(packageDir, pluginId, displayTitle)) {
        setStatus(QStringLiteral("Failed to write metadata.json."), true);
        return false;
    }

    if (!writeSplashQml(packageDir, destMediaName)) {
        setStatus(QStringLiteral("Failed to generate contents/splash/Splash.qml."), true);
        return false;
    }

    setStatus(QStringLiteral("Created splash package at %1").arg(packageDir), false);
    return true;
}