#include <map>
#include <string>

const std::map<std::string, std::string> headless_packages_json = {
    {
        "projectRelativeDirPath", "packages.json"
    },
    {
        "content", R"raw(
{
  "dependencies": {
    "com.wudgine.debug": "1.0.0"
  }
}
)raw"
    }
};
