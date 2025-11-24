#pragma once

#include "Pathes.hpp"

namespace Wudgine::Hub::CLI {

class API {
public:

    static std::vector<std::string> GetEditorList();
    static void CreateProject();

private:
    static bool _isEditorInstalled(const fs::path& editorPath);
};

}