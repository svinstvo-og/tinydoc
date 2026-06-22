#include "extractor.h"
#include "parser.h"
#include <iostream>

static bool isSupportedFile(const std::filesystem::path& p) {
    auto ext = p.extension();
    return ext == ".h" || ext == ".cpp" || ext == ".java";
}

Project Extractor::extract(const std::filesystem::path& inputDir) {
    Project project;
    Parser parser;
    int fileCount = 0;

    for (const auto& entry : std::filesystem::recursive_directory_iterator(inputDir)) {
        if (!entry.is_regular_file()) continue;
        if (!isSupportedFile(entry.path())) continue;

        ParsedFile pf = parser.parse(entry.path());
        ++fileCount;

        for (auto& cls : pf.classes) {
            auto it = project.classes.find(cls.name);
            if (it == project.classes.end()) {
                project.classes[cls.name] = std::move(cls);
            } else {
                // Merge members from subsequent files (e.g., .cpp complements .h)
                for (auto& mem : cls.members) {
                    it->second.members.push_back(std::move(mem));
                }
            }
        }
    }

    std::cout << "Parsed " << fileCount << " file(s), found "
              << project.classes.size() << " class(es).\n";
    return project;
}
