#pragma once

#include "QString"
#include "QVariant"
#include "QVariantMap"
#include "QDir"
#include "QFile"
#include "QFileInfo"
#include "QSaveFile"
#include "QJsonDocument"
#include "QJsonObject"
#include "QJsonParseError"
#include "QDebug"

#ifndef PROJECTCONFIG_H
#define PROJECTCONFIG_H

class ProjectConfig {
public:
    static constexpr int kCurrentVersion = 1;
    static inline const QString kFormatName = QStringLiteral("FerryProject");

    ProjectConfig() = default;

    // Generic key/value access (Use dotted keys like "editor.fontSize")
    void setValue(const QString &key, const QVariant &value) {
        qDebug() << "setValue() -> value: " << value;
        m_values.insert(key, value);
    }
    QVariant value(const QString &key, const QVariant &defaultValue = QVariant()) {
        return m_values.value(key, defaultValue);
    }
    bool contains(const QString &key) const { return m_values.contains(key); }
    void remove(const QString &key) { m_values.remove(key); }
    void clear() { m_values.clear(); }
    QStringList keys() const { return m_values.keys(); }

    // TODO: Convience helpers for types JSON can't store nativly.

    // File I/O
    // Both return false on failure and fill *error (if given) with a message.
    bool save(const QString &filePath, QString *error = nullptr) const {
        qDebug() << "save() -> filePath: " << filePath;
        const QDir dir = QFileInfo(filePath).absoluteDir();
        if (!dir.exists() && !dir.mkpath("."))
        {
            qCritical() << "Cannot create directory for json file.";
            return fail(error, QObject::tr("Cannot create directory: %1").arg(dir.absolutePath()));
        }
        // QSaveFile writes to a temp file and renames on commit, so a crash
        // mid-write can't corrupt an existing project file.
        QSaveFile file(filePath);
        if (!file.open(QIODevice::WriteOnly))
        {
            qCritical() << "Cannot open file for writing: " << file.errorString();
            return fail(error, QObject::tr("Cannot open file for writing: %1").arg(file.errorString()));
        }
        const QByteArray data = QJsonDocument(toJson()).toJson(QJsonDocument::Indented);
        if (file.write(data) != data.size())
        {
            qCritical() << "Error while writting data to json file: " << file.errorString();
            return fail(error, QObject::tr("Write failed: %1").arg(file.errorString()));
        }
        if (!file.commit())
        {
            qCritical() << "Error on saving file: " << file.errorString();
            return fail(error, QObject::tr("Cannot save file: %1").arg(file.errorString()));
        }
        qDebug() << "JSON file created and data saved into it successfully in " << filePath;
        return true;
    }

    bool load(const QString &filePath, QString *error = nullptr) {
        qDebug() << "Loading project config JSON file from " << filePath;
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly))
        {
            qCritical() << "Error on openning JSON file: " << file.errorString();
            return fail(error, QObject::tr("Cannot open file: %1").arg(file.errorString()));
        }
        QJsonParseError parseError;
        const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
        if (parseError.error != QJsonParseError::NoError)
        {
            qCritical() << "Error Invalid JSON file. Offset: " << parseError.offset
                        << "Error Message: " << parseError.errorString();
            return fail(error, QObject::tr("Invalid JSON (offset %1): %2")
                                   .arg(parseError.offset)
                                   .arg(parseError.errorString()));
        }
        if (!doc.isObject())
        {
            qCritical() << "Project JSON file root must be an object.";
            return fail(error, QObject::tr("Project file root must be an object."));
        }
        qDebug() << "Project JSON file loaded successfully. Begin to load data from JSON...";
        return fromJson(doc.object(), error);
    }

    QJsonObject toJson() const {
        qDebug() << "Begin putting VriantMap into JSON...";
        QJsonObject root;
        root["format"] = kFormatName;
        root["version"] = kCurrentVersion;
        root["settings"] = QJsonObject::fromVariantMap(m_values);
        return root;
    }

    bool fromJson(const QJsonObject &root, QString *error = nullptr) {
        qDebug() << "Begin setting VariantMap from JSON...";
        if (root.value("format").toString() != kFormatName)
        {
            qCritical() << "Error, JSON has not valid format value. Format: " <<
                root.value("format") << ", expected: " << kFormatName;
            return fail(error, QObject::tr("Not a valid project file."));
        }
        const int version = root.value("version").toInt(-1);
        if (version < 1)
        {
            qCritical() << "Project JSON file has a missing or invalid version. " << version;
            return fail(error, QObject::tr("Project file has a missing or invalid version."));
        }
        if (version > kCurrentVersion)
        {
            qCritical() << "Project JSON was created by a newer version of the application: v" << version;
            return fail(error, QObject::tr("Project file was created by a newer version of the application (v%1).").arg(version));
        }
        QJsonObject settings = root.value("settings").toObject();
        m_migrated = false;
        if (version < kCurrentVersion) {
            qDebug() << "Project JSON was created by an older version of the application: "
                     << version << ". Begin migrate to current version...";
            migrate(settings, version);
            m_migrated = true;
        }
        m_values = settings.toVariantMap();
        qDebug() << "VariantMap set successfully.";
        return true;
    }

    bool wasMigrated() const { return m_migrated; }

private:
    static bool fail(QString *error, const QString &message) {
        if (error)
        {
            qDebug() << "fail() -> Error message: " << message;
            *error = message;
        }
        return false;
    }

    static void migrate(QJsonObject &settings, int fromVersion) {
        Q_UNUSED(settings);
        switch (fromVersion) {
        case 1:
            // TODO: v1 -> v2: rename keys, defaults, and etc.
            Q_FALLTHROUGH();
        default:
            break;
        }
    }

    QVariantMap m_values;
    bool m_migrated = false;
};

#endif // PROJECTCONFIG_H
