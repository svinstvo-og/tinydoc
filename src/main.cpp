#include "extractor.h"
#include "generator.h"
#include <filesystem>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: tinydoc <input_dir> <output_dir>\n";
        return 1;
    }

    std::filesystem::path inputDir(argv[1]);
    std::filesystem::path outputDir(argv[2]);

    if (!std::filesystem::is_directory(inputDir)) {
        std::cerr << "Error: '" << inputDir.string() << "' is not a directory.\n";
        return 1;
    }

    Extractor extractor;
    Project project = extractor.extract(inputDir);

    Generator generator;
    generator.generate(project, outputDir);

    return 0;
}
