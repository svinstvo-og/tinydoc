#include "parser.h"
#include <fstream>
#include <memory>
#include <regex>
#include <sstream>

static std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static DocBlock parseDocBlock(const std::vector<std::string>& lines) {
    DocBlock doc;
    std::regex paramRe(R"(@param\s+(\w+)\s+(.*))");
    std::regex returnRe(R"(@returns?\s+(.*))");
    std::smatch m;
    bool firstContent = true;

    for (const auto& raw : lines) {
        // Strip leading " * " decoration
        std::string line = raw;
        std::regex strip(R"(^\s*\*\s?)");
        line = std::regex_replace(line, strip, "");
        line = trim(line);
        if (line.empty()) continue;

        if (std::regex_search(line, m, paramRe)) {
            doc.params.push_back({m[1].str(), trim(m[2].str())});
        } else if (std::regex_search(line, m, returnRe)) {
            doc.returnDesc = trim(m[1].str());
        } else {
            if (firstContent) {
                doc.summary = line;
                firstContent = false;
            } else {
                if (!doc.description.empty()) doc.description += " ";
                doc.description += line;
            }
        }
    }
    return doc;
}

static bool isJava(const std::filesystem::path& p) {
    return p.extension() == ".java";
}

ParsedFile Parser::parse(const std::filesystem::path& filePath) {
    ParsedFile result;
    result.path = filePath;

    auto file = std::make_unique<std::ifstream>(filePath);
    if (!file->is_open()) return result;

    // Regexes
    std::regex docOpen(R"(^\s*/\*\*)");
    std::regex docClose(R"(\*/)");
    std::regex docLine(R"(^\s*\*\s?(.*))");

    std::regex cppClass(R"(^\s*(?:class|struct)\s+(\w+))");
    std::regex javaClass(R"(\bclass\s+(\w+))");
    std::regex methodRe(R"(^\s*(?:(?:public|private|protected|static|virtual|inline|explicit|final|abstract|synchronized|override|const)\s+)*(?:[\w:<>\[\]*&]+\s+)+(\w+)\s*\([^)]*\)\s*(?:const\s*)?(?:override\s*)?(?:final\s*)?[{;])");
    std::regex varRe(R"(^\s*(?:(?:public|private|protected|static|final|const)\s+)*(?:[\w:<>\[\]*&]+)\s+(\w+)\s*(?:=\s*[^;]+)?;)");

    bool inDoc = false;
    std::vector<std::string> docLines;
    std::unique_ptr<DocBlock> pending;

    // Track current class context
    std::string currentClass;
    // class name -> index in result.classes
    std::map<std::string, size_t> classIndex;

    std::string line;
    while (std::getline(*file, line)) {
        if (!inDoc) {
            if (std::regex_search(line, docOpen)) {
                docLines.clear();
                std::string rest = std::regex_replace(line, std::regex(R"(^\s*/\*\*\s?)"), "");
                // Single-line /** ... */ — close immediately
                if (std::regex_search(rest, docClose)) {
                    rest = std::regex_replace(rest, std::regex(R"(\s*\*/.*$)"), "");
                    if (!trim(rest).empty()) docLines.push_back(rest);
                    pending = std::make_unique<DocBlock>(parseDocBlock(docLines));
                } else {
                    if (!trim(rest).empty()) docLines.push_back(rest);
                    inDoc = true;
                }
                continue;
            }
            // Skip blank lines between doc close and declaration
            if (trim(line).empty()) continue;

            if (pending) {
                std::smatch m;
                bool java = isJava(filePath);
                bool matched = false;

                // Try class
                if (!matched && std::regex_search(line, m, java ? javaClass : cppClass)) {
                    ClassDecl cls;
                    cls.name = m[1].str();
                    cls.sourceFile = filePath.filename().string();
                    cls.doc = *pending;
                    currentClass = cls.name;
                    classIndex[cls.name] = result.classes.size();
                    result.classes.push_back(std::move(cls));
                    matched = true;
                }

                // Try method
                if (!matched && std::regex_search(line, m, methodRe)) {
                    MemberDecl mem;
                    mem.kind = MemberDecl::Kind::Method;
                    mem.name = m[1].str();
                    mem.signature = trim(line);
                    mem.doc = *pending;
                    if (!currentClass.empty() && classIndex.count(currentClass)) {
                        result.classes[classIndex[currentClass]].members.push_back(std::move(mem));
                    }
                    matched = true;
                }

                // Try variable
                if (!matched && std::regex_search(line, m, varRe)) {
                    MemberDecl mem;
                    mem.kind = MemberDecl::Kind::Variable;
                    mem.name = m[1].str();
                    mem.signature = trim(line);
                    mem.doc = *pending;
                    if (!currentClass.empty() && classIndex.count(currentClass)) {
                        result.classes[classIndex[currentClass]].members.push_back(std::move(mem));
                    }
                    matched = true;
                }

                pending.reset();
            }

            // Track entering a class without a doc block (so members can still be attributed)
            {
                std::smatch m;
                bool java = isJava(filePath);
                if (std::regex_search(line, m, java ? javaClass : cppClass)) {
                    std::string name = m[1].str();
                    if (!classIndex.count(name)) {
                        ClassDecl cls;
                        cls.name = name;
                        cls.sourceFile = filePath.filename().string();
                        currentClass = name;
                        classIndex[name] = result.classes.size();
                        result.classes.push_back(std::move(cls));
                    } else {
                        currentClass = name;
                    }
                }
            }

        } else {
            // Inside a doc block
            if (std::regex_search(line, docClose)) {
                // Capture content before */
                std::string rest = std::regex_replace(line, std::regex(R"(\s*\*/.*$)"), "");
                rest = std::regex_replace(rest, std::regex(R"(^\s*\*\s?)"), "");
                if (!trim(rest).empty()) docLines.push_back(rest);
                inDoc = false;
                pending = std::make_unique<DocBlock>(parseDocBlock(docLines));
            } else {
                docLines.push_back(line);
            }
        }
    }

    return result;
}
