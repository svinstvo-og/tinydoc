1. Project Overview

Objective: Build a command-line C++ application that reads C++ source and header files, extracts specially formatted comments, and generates a static HTML site documenting the codebase's classes and methods.
Goal: Prove mastery of C++ syntax, Object-Oriented design, Standard Template Library (STL) containers, file I/O, and memory management.
2. Scope & Limitations

To keep this achievable for a university project, we are not building a full C++ compiler.

    The parser will rely on string matching/regular expressions (std::regex), not a complex Abstract Syntax Tree (AST).

    We will support only basic structural elements: Classes, Methods, and Member Variables.

    We will support a single style of doc-block (e.g., / ... */).

3. Core Features (Functional Requirements)

    Configuration: The user should be able to pass command-line arguments to specify the input_directory and output_directory.

    File System Traversal: The application must recursively find all .h and .cpp files in the given input directory.

    Extraction: The app must extract:

        Class descriptions.

        Method descriptions, parameters (@param), and return values (@return).

    HTML Generation:

        Generate an index.html (Home page listing all classes).

        Generate an individual [ClassName].html page for each class, detailing its methods and variables.

4. Technical Constraints (Non-Functional Requirements)

    Memory Management: Must use smart pointers (e.g., std::unique_ptr) to build the internal document tree to ensure zero memory leaks. No raw new/delete calls unless explicitly required to demonstrate raw pointer knowledge.

    STL Usage: Must heavily utilize std::vector, std::string, std::map (or std::unordered_map), and <fstream>.

    Standard: C++17 or C++20 (specifically to use std::filesystem for directory traversal).

    Architecture: Must follow clean decomposition with separate .h (declarations) and .cpp (implementations) files.
