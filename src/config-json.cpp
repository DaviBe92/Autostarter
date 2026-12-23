#include "config.hpp"
#include <algorithm>

/**
 * @brief Serializes the configuration to JSON format
 * @return QJsonObject containing all configuration data
 */
QJsonObject PluginConfig::ToJson() const
{
	// Create root JSON object
	QJsonObject json;
	json["enabled"] = enabled;
	json["currentLoadout"] = QString::fromStdString(currentLoadout);
	json["askToLaunch"] = askToLaunch;
	json["autoclose"] = autoclose;

	// Serialize loadouts array
	QJsonArray loadoutsArray;
	for (const auto &loadout : loadouts) {
		// Create loadout object
		QJsonObject loadoutObj;
		loadoutObj["name"] = QString::fromStdString(loadout.name);

		// Serialize programs in loadout
		QJsonArray programsArray;
		for (const auto &program : loadout.programs) {
			QJsonObject programObj;
			programObj["path"] =
				QString::fromStdString(program.path);
			programObj["executable"] =
				QString::fromStdString(program.executable);
			programObj["minimized"] = program.minimized;
			programObj["autoclose"] = program.autoclose;
			programObj["delaySeconds"] = program.delaySeconds;
			programObj["arguments"] = QString::fromStdString(program.arguments);
			programsArray.append(programObj);
		}
		loadoutObj["programs"] = programsArray;

		loadoutsArray.append(loadoutObj);
	}
	json["loadouts"] = loadoutsArray;

	return json;
}

/**
 * @brief Deserializes configuration from JSON format
 * @param json QJsonObject containing configuration data
 */
void PluginConfig::FromJson(const QJsonObject &json)
{
	// Load basic settings
	enabled = json["enabled"].toBool(false);
	currentLoadout = json["currentLoadout"].toString().toStdString();
	askToLaunch = json["askToLaunch"].toBool(true);
	autoclose = json["autoclose"].toBool(false);

	// Parse loadouts array
	loadouts.clear();
	QJsonArray loadoutsArray = json["loadouts"].toArray();
	for (const auto &loadoutVal : loadoutsArray) {
		QJsonObject loadoutObj = loadoutVal.toObject();
		Loadout loadout;
		loadout.name = loadoutObj["name"].toString().toStdString();

		QJsonArray programsArray = loadoutObj["programs"].toArray();
		for (const auto &programVal : programsArray) {
			QJsonObject programObj = programVal.toObject();
			Program program;
			program.path =
				programObj["path"].toString().toStdString();
			program.executable = programObj["executable"]
						     .toString()
						     .toStdString();
			program.minimized = programObj["minimized"].toBool(false);
			program.autoclose = programObj["autoclose"].toBool(true);
			program.delaySeconds = std::clamp(programObj["delaySeconds"].toInt(), 0, 3600);
			program.arguments = programObj["arguments"].toString().toStdString();
			loadout.programs.push_back(program);
		}

		loadouts.push_back(loadout);
	}
}
