#include <map>
#include <string>

const std::map<std::string, std::string> packages_json = {
    {
        "projectRelativeDirPath", "packages.json"
    },
    {
        "content", R"raw(
{
  "dependencies": {
    "com.wudgine.debug": "1.0.0",
    "com.wudgine.runtime": "1.0.0",
    "com.wudgine.render": "1.0.0",
    "com.wudgine.graphics": "1.0.0",
    "com.wudgine.hull": "1.0.0"
  }
}
)raw"
    }
};
