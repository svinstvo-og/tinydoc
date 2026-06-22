#pragma once
#include <filesystem>
#include <map>
#include <string>
#include <vector>

struct ParamTag {
    std::string name;
    std::string description;
};

struct DocBlock {
    std::string summary;
    std::string description;
    std::vector<ParamTag> params;
    std::string returnDesc;
};

struct MemberDecl {
    enum class Kind { Method, Variable };
    Kind kind;
    std::string name;
    std::string signature;
    DocBlock doc;
};

struct ClassDecl {
    std::string name;
    std::string sourceFile;
    DocBlock doc;
    std::vector<MemberDecl> members;
};

struct ParsedFile {
    std::filesystem::path path;
    std::vector<ClassDecl> classes;
};

struct Project {
    std::map<std::string, ClassDecl> classes;
};
