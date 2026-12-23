// Checks that every setting survives being saved and loaded again.
#include "config.hpp"
#include <cstdio>

struct ConfigTest {
	static int Run()
	{
		int failures = 0;
		const auto check = [&failures](bool ok, const char *what) {
			if (!ok) {
				std::printf("FAILED: %s\n", what);
				++failures;
			}
		};

		// Every value differs from its default, so a forgotten field can't pass by accident.
		PluginConfig saved;
		saved.enabled = true;
		saved.askToLaunch = false;
		saved.autoclose = true;
		saved.currentLoadout = "Str\xC3\xA9" "am";
		saved.loadouts = {{"Empty", {}},
				  {"Str\xC3\xA9" "am",
				   {{"C:/Space Dir", "app.exe", true, false, 5, "--profile \"My Profile\""},
				    {"shell:AppsFolder", "Package!App"}}}};

		PluginConfig loaded;
		loaded.FromJson(QJsonDocument::fromJson(QJsonDocument(saved.ToJson()).toJson()).object());

		check(loaded.enabled, "enabled");
		check(!loaded.askToLaunch, "askToLaunch");
		check(loaded.autoclose, "autoclose");
		check(loaded.currentLoadout == saved.currentLoadout, "currentLoadout");
		check(loaded.loadouts.size() == 2, "number of loadouts");
		if (failures)
			return failures;

		check(loaded.loadouts[0].name == "Empty" && loaded.loadouts[0].programs.empty(), "empty loadout");
		check(loaded.loadouts[1].name == saved.loadouts[1].name, "loadout name");
		check(loaded.loadouts[1].programs.size() == 2, "number of programs");
		if (failures)
			return failures;

		for (size_t i = 0; i < 2; ++i) {
			const auto &a = saved.loadouts[1].programs[i];
			const auto &b = loaded.loadouts[1].programs[i];
			check(a.path == b.path, "path");
			check(a.executable == b.executable, "executable");
			check(a.minimized == b.minimized, "minimized");
			check(a.autoclose == b.autoclose, "program autoclose");
			check(a.delaySeconds == b.delaySeconds, "delaySeconds");
			check(a.arguments == b.arguments, "arguments");
		}

		// Out of range delays from a hand-edited file are limited.
		loaded.FromJson(QJsonDocument::fromJson(
					R"({"loadouts":[{"name":"L","programs":[{"delaySeconds":-1},{"delaySeconds":9999}]}]})")
					.object());
		check(loaded.loadouts[0].programs[0].delaySeconds == 0, "negative delay");
		check(loaded.loadouts[0].programs[1].delaySeconds == 3600, "too long delay");
		return failures;
	}
};

int main()
{
	return ConfigTest::Run() ? 1 : 0;
}
