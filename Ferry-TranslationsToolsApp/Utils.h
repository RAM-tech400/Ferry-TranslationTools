/*
 * This utils header contains common most usually functions that used everywhere
 * in the project.
 */

#include "QVariantList"
#include "QString"
#include "QFile"
#include "QObject"
#include "QJsonParseError"
#include "QJsonDocument"
#include "QJsonArray"

#ifndef UTILS_H
#define UTILS_H

QJsonArray languagesJsonToList(const QString &jsonFilePath) {
    QFile jsonFile(jsonFilePath);
    if (!jsonFile.open(QIODevice::ReadOnly))
        throw QObject::tr("ERROR: Cannot open json file in read-only mode. %1")
            .arg(jsonFile.errorString()).toStdString();
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(jsonFile.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError)
        throw QObject::tr("ERROR: Cannot parse json file.\nOffset: %1\nMessage: %2")
            .arg(parseError.offset, parseError.error).toStdString();
    if (doc.isEmpty())
        throw QObject::tr("ERROR: This json is empty.");
    if (!doc.isArray())
        throw QObject::tr("ERROR: Expected the languages json begins with array.").toStdString();
    return doc.array();
}

#endif // UTILS_H
