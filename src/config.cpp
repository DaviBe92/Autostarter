#include "config.hpp"
#include <obs-module.h>
#include <util/platform.h>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <algorithm>

/**
 * @brief Returns the singleton instance of PluginConfig
 */
PluginConfig& PluginConfig::Get()
{
    static PluginConfig instance;
    return instance;
}

/**
 * @brief Constructs the path to the config file
 * @return QString containing the full path to config.json
 */
QString PluginConfig::GetConfigPath()
{
	char *config_dir = obs_module_config_path("");
	if (!config_dir)
		return QString();

	QString path = QString::fromUtf8(config_dir);
	bfree(config_dir);

	return QDir(path).filePath("config.json");
}

bool PluginConfig::Save()
{
	QString configPath = GetConfigPath();
	QSaveFile file(configPath);
	const auto data = QJsonDocument(ToJson()).toJson(QJsonDocument::Indented);
	if (configPath.isEmpty() || !QDir().mkpath(QFileInfo(configPath).absolutePath()) ||
	    !file.open(QIODevice::WriteOnly) || file.write(data) != data.size() || !file.commit()) {
		blog(LOG_WARNING, "[Autostarter] Could not save configuration");
		return false;
	}
	return true;
}

void PluginConfig::Load()
{
	QString configPath = GetConfigPath();
	QFile file(configPath);
	if (!configPath.isEmpty() && file.exists()) {
		const auto doc = file.open(QIODevice::ReadOnly)
					 ? QJsonDocument::fromJson(file.readAll())
					 : QJsonDocument();
		if (doc.isObject())
			FromJson(doc.object());
		else {
			// Saving would overwrite the file with defaults, so keep a copy the user can repair.
			const QString backup = configPath + ".bad";
			QFile::remove(backup);
			const bool kept = QFile::copy(configPath, backup);
			blog(LOG_WARNING, "[Autostarter] Could not read configuration, %s",
			     kept ? "kept a copy as config.json.bad" : "and could not make a copy of it");
		}
	}
	if (loadouts.empty())
		InitDefaultLoadout();
	if (!GetLoadout(currentLoadout))
		currentLoadout = loadouts.front().name;
}

bool PluginConfig::AddLoadout(const std::string &name)
{
	Loadout loadout;
	loadout.name = name;
	// Check if loadout with the same name already exists
	if (std::find_if(loadouts.begin(), loadouts.end(),
			 [&name](const Loadout &l) {
				 return l.name == name;
			 }) != loadouts.end()) {
		return false;
	}
	loadouts.push_back(loadout);
	return true;
}

void PluginConfig::RemoveLoadout(const std::string &name)
{
	loadouts.erase(std::remove_if(loadouts.begin(), loadouts.end(),
				      [&name](const Loadout &l) {
					      return l.name == name;
				      }),
		       loadouts.end());
}

Loadout *PluginConfig::GetLoadout(const std::string &name)
{
	auto it = std::find_if(loadouts.begin(), loadouts.end(),
			       [&name](const Loadout &l) {
				       return l.name == name;
			       });
	return it != loadouts.end() ? &(*it) : nullptr;
}

void PluginConfig::InitDefaultLoadout()
{
	Loadout loadout;
	loadout.name = "Default";
	loadouts.push_back(loadout);
}
