#include "generator.h"
#include <fstream>
#include <iostream>

static const std::string CSS = R"(
  body { font-family: sans-serif; max-width: 860px; margin: 2rem auto; padding: 0 1rem; color: #222; }
  h1 { border-bottom: 2px solid #444; padding-bottom: .4rem; }
  h2 { border-bottom: 1px solid #ccc; padding-bottom: .2rem; margin-top: 2rem; }
  dt { margin-top: 1.2rem; }
  code { background: #f4f4f4; padding: .1rem .3rem; border-radius: 3px; font-size: .9em; }
  dt code { font-size: 1em; }
  dd { margin: .4rem 0 0 1.2rem; }
  table { border-collapse: collapse; margin-top: .4rem; }
  td, th { border: 1px solid #ddd; padding: .25rem .6rem; text-align: left; font-size: .9em; }
  th { background: #f0f0f0; }
  a { color: #0057b7; }
  .source { color: #888; font-size: .85em; }
  .back { font-size: .9em; }
)";

static std::string htmlEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            default:  out += c;
        }
    }
    return out;
}

static std::string page(const std::string& title, const std::string& body) {
    return "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n"
           "<meta charset=\"UTF-8\">\n"
           "<title>" + htmlEscape(title) + "</title>\n"
           "<style>" + CSS + "</style>\n"
           "</head>\n<body>\n" + body + "\n</body>\n</html>\n";
}

static std::string renderDocBlock(const DocBlock& doc) {
    std::string html;
    if (!doc.summary.empty())
        html += "<p>" + htmlEscape(doc.summary) + "</p>\n";
    if (!doc.description.empty())
        html += "<p>" + htmlEscape(doc.description) + "</p>\n";
    if (!doc.params.empty()) {
        html += "<table><tr><th>Param</th><th>Description</th></tr>\n";
        for (const auto& p : doc.params)
            html += "<tr><td><code>" + htmlEscape(p.name) + "</code></td><td>"
                  + htmlEscape(p.description) + "</td></tr>\n";
        html += "</table>\n";
    }
    if (!doc.returnDesc.empty())
        html += "<p><strong>Returns:</strong> " + htmlEscape(doc.returnDesc) + "</p>\n";
    return html;
}

void Generator::generate(const Project& project, const std::filesystem::path& outputDir) {
    std::filesystem::create_directories(outputDir);

    // index.html
    {
        std::string body = "<h1>TinyDoc</h1>\n<ul>\n";
        for (const auto& [name, cls] : project.classes) {
            body += "<li><a href=\"" + htmlEscape(name) + ".html\">"
                  + htmlEscape(name) + "</a>";
            if (!cls.doc.summary.empty())
                body += " &mdash; " + htmlEscape(cls.doc.summary);
            if (!cls.sourceFile.empty())
                body += " <span class=\"source\">(" + htmlEscape(cls.sourceFile) + ")</span>";
            body += "</li>\n";
        }
        body += "</ul>\n";

        std::ofstream f(outputDir / "index.html");
        f << page("TinyDoc — Index", body);
        std::cout << "Generated " << (outputDir / "index.html").string() << "\n";
    }

    // ClassName.html
    for (const auto& [name, cls] : project.classes) {
        std::string body = "<p class=\"back\"><a href=\"index.html\">&larr; Index</a></p>\n";
        body += "<h1>" + htmlEscape(name) + "</h1>\n";
        if (!cls.sourceFile.empty())
            body += "<p class=\"source\">" + htmlEscape(cls.sourceFile) + "</p>\n";
        body += renderDocBlock(cls.doc);

        // Methods
        std::string methodsDl;
        for (const auto& mem : cls.members) {
            if (mem.kind != MemberDecl::Kind::Method) continue;
            methodsDl += "<dt><code>" + htmlEscape(mem.signature) + "</code></dt>\n";
            methodsDl += "<dd>" + renderDocBlock(mem.doc) + "</dd>\n";
        }
        if (!methodsDl.empty())
            body += "<h2>Methods</h2>\n<dl>\n" + methodsDl + "</dl>\n";

        // Fields
        std::string fieldsDl;
        for (const auto& mem : cls.members) {
            if (mem.kind != MemberDecl::Kind::Variable) continue;
            fieldsDl += "<dt><code>" + htmlEscape(mem.signature) + "</code></dt>\n";
            fieldsDl += "<dd>" + renderDocBlock(mem.doc) + "</dd>\n";
        }
        if (!fieldsDl.empty())
            body += "<h2>Fields</h2>\n<dl>\n" + fieldsDl + "</dl>\n";

        std::filesystem::path outFile = outputDir / (name + ".html");
        std::ofstream f(outFile);
        f << page(name, body);
        std::cout << "Generated " << outFile.string() << "\n";
    }
}
