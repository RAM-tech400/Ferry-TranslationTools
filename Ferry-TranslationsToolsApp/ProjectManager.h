#pragma once

#include "QObject"
#include "ProjectConfig.h"
#include "QSettings"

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
        qDebug() << "Setting project name: " << v;
        m_name = v;
    }

    void setSourceLanguageCode(const QString &v) {
        if (v == m_source_language_code)
            return;
        qDebug() << "Setting project source language code: " << v;
        m_source_language_code = v;
    }

    void setSourceFilePath(const QString &v) {
        if (v == m_source_file_path)
            return;
        qDebug() << "Setting project source file path: " << v;
        m_source_file_path = v;
    }

    bool save(QString *error = nullptr) {
        if (m_filePath.isEmpty()) {
            qCritical() << "Project has no file path yet.";
            if (error) *error = tr("Project has no file path yet.");
            return false;
        }
        return saveAs(m_filePath, error);
    }

    bool saveAs (const QString &filePath, QString *error = nullptr) {
        qDebug() << "Begin to saving file into " << filePath;
        ProjectConfig cfg;
        cfg.setValue("project.name", m_name);
        cfg.setValue("project.sourceLanguageCode", m_source_language_code);
        cfg.setValue("project.sourceFilePath", m_source_file_path);
        // TODO: For now we just save project name and source language yet, change it later.
        if (!cfg.save(filePath, error))
        {
            qCritical() << "Saving project config returns fail!";
            return false;
        }
        qDebug() << "Project data saved into config JSON file successfully. Path:"
                     << filePath << "; Updating m_filePath...";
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
        qDebug() << "Project loaded successfully. Setting name and filePath";
        m_name = cfg.value("project.name").toString();
        m_source_file_path = cfg.value("project.sourceFilePath").toString();
        m_source_language_code = cfg.value("project.sourceLanguageCode").toString();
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

    struct RecentEntry {
        QString path;
        QString name;
    };

    Project *current() const { return m_current.get(); }

    QVector<RecentEntry> recentList() const { return m_recentList; }

    bool newProject(const QString &name, const QString &filePath, QString *error = nullptr) {
        qDebug() << "Begin create new project: name = " << name << ", file path = " << filePath;
        auto p = std::make_unique<Project>();
        p->setName(name);
        if (!p->saveAs(filePath, error))
        {
            qCritical() << "Cannot create new project called **" << name << "** into " << filePath;
            return false;
        }
        m_current = std::move(p);
        return true;
    }

    bool openProject(const QString &filePath, QString *error = nullptr) {
        qDebug() << "Openning project from " << filePath;
        auto p = std::make_unique<Project>();
        if (!p->load(filePath, error))
        {
            qCritical() << "Cannot open project from " << filePath;
            return false;
        }
        qDebug() << "Project **" << p->name() << "** opened successfully. Setting it as current...";
        m_current = std::move(p);
        addRecent(m_current->filePath(), m_current->name());
        return true;
    }

    void loadRecent() {
        QSettings settings;
        int size = settings.beginReadArray("recentProjects");
        m_recentList.clear();
        for (int i = 0; i < size; ++i) {
            settings.setArrayIndex(i);
            QString path = settings.value("path").toString();
            QString name = settings.value("name", "Unknown").toString();
            m_recentList.append({path, name});
        }
        qDebug() << "[ProjectManager.loadRecent] Recent list loaded from settings successfully."
                    "List size: " << m_recentList.size();
    }

    std::unique_ptr<Project> m_current;

private:
    void addRecent(const QString &path, const QString &name) {
        loadRecent(); // Load recent before adding to fill empty m_recentList.
        QString cleanDirPath = QDir::cleanPath(QFileInfo(path).absoluteFilePath());
        for (int i = 0; i < m_recentList.size(); ++i) {
            if (m_recentList[i].path == cleanDirPath) {
                m_recentList.remove(i);
                break;
            }
        }
        m_recentList.prepend({cleanDirPath, name});
        qDebug() << "[ProjectManager.addRecent] " << name << " project added to "
                    "recent list successfully. List size: " << m_recentList.size();
        saveRecent();
    }

    void saveRecent() {
        qDebug() << "[ProjectManager.saveRecent] Saving recent project list into application settings...";
        QSettings settings;
        settings.beginWriteArray("recentProjects", m_recentList.size());
        for (int i = 0; i < m_recentList.size(); ++i) {
            settings.setArrayIndex(i);
            settings.setValue("path", m_recentList[i].path);
            settings.setValue("name", m_recentList[i].name);
        }
        settings.endArray();
    }

    QVector<RecentEntry> m_recentList;
};
#endif // PROJECTMANAGER_H
