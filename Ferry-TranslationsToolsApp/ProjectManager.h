#pragma once

#include "QObject"
#include "ProjectConfig.h"

#ifndef PROJECTMANAGER_H
#define PROJECTMANAGER_H

class Project : public QObject {
    Q_OBJECT
public:
    explicit Project(QObject *parent = nullptr) : QObject(parent) {}

    QString filePath() const { return m_filePath; }
    QString name() const { return m_name; }
    QString sourceLanguageCode() const { return m_source_language_code; }
    QString sourceFilePath() const { return m_source_file_path; }
    // TODO: Add more information of project if needed in future.

    void setName(const QString &v) {
        if (v == m_name)
            return;
        m_name = v;
    }

    void setSourceLanguageCode(const QString &v) {
        if (v == m_source_language_code)
            return;
        m_source_language_code = v;
    }

    void setSourceFilePath(const QString &v) {
        if (v == m_source_file_path)
            return;
        m_source_file_path = v;
    }

    bool save(QString *error = nullptr) {
        if (m_filePath.isEmpty()) {
            if (error) *error = tr("Project has no file path yet.");
            return false;
        }
        return saveAs(m_filePath, error);
    }

    bool saveAs (const QString &filePath, QString *error = nullptr) {
        ProjectConfig cfg;
        cfg.setValue("project.name", m_name);
        cfg.setValue("project.sourceLanguageCode", m_source_language_code);
        cfg.setValue("project.sourceFilePath", m_source_file_path);
        // TODO: For now we just save project name and source language yet, change it later.
        if (!cfg.save(filePath, error))
            return false;
        m_filePath = QDir::cleanPath(QFileInfo(filePath).absoluteFilePath());
        return true;
    }

    bool load(const QString &filePath, QString *error = nullptr) {
        ProjectConfig cfg;
        if (!cfg.load(filePath, error))
        {
            qCritical() << "Cannot load project. ProjectConfing.load() goes fial.";
            return false;
        }
        m_name = cfg.value("project.name").toString();
        m_filePath = QDir::cleanPath(QFileInfo(filePath).absoluteFilePath());
        return true;
    }

private:
    QString m_name;
    QString m_filePath;
    QString m_source_language_code;
    QString m_source_file_path;
};

// Project Manager for managing all projects.

class ProjectManager : public QObject {
    Q_OBJECT
public:
    Project *current() const { return m_current.get(); }
    bool newProject(const QString &name, const QString &filePath, QString *error = nullptr) {
        auto p = std::make_unique<Project>();
        p->setName(name);
        if (!p->saveAs(filePath, error))
            return false;
        m_current = std::move(p);
        return true;
    }

    bool openProject(const QString &filePath, QString *error = nullptr) {
        auto p = std::make_unique<Project>();
        if (!p->load(filePath, error))
            return false;
        m_current = std::move(p);
        return true;
    }

    std::unique_ptr<Project> m_current;
};
#endif // PROJECTMANAGER_H
