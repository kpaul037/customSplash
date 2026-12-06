#pragma once

#include <QObject>
#include <QString>
#include <QUrl>
#include <qqmlregistration.h>

class SplashGenerator : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)
    Q_PROPERTY(bool lastError READ lastError NOTIFY lastErrorChanged)

public:
    explicit SplashGenerator(QObject *parent = nullptr);

    QString statusMessage() const { return m_statusMessage; }
    bool lastError() const { return m_lastError; }

    Q_INVOKABLE bool createSplashPackage(const QString &rawName,
                                         const QUrl &mediaUrl,
                                         const QString &themeTitle = QString());

Q_SIGNALS:
    void statusMessageChanged();
    void lastErrorChanged();

private:
    static QString sanitizePackageSlug(const QString &rawName);
    static QString normalizeLocalPath(const QUrl &url);
    bool writeMetadataJson(const QString &packageDir,
                           const QString &pluginId,
                           const QString &title) const;
    bool writeSplashQml(const QString &packageDir, const QString &mediaFileName) const;
    void setStatus(const QString &message, bool isError);

    QString m_statusMessage;
    bool m_lastError = false;
};