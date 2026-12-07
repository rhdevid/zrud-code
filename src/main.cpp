#include "zrud/lexer.h"
#include "zrud/parser.h"
#include "zrud/codegen.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace zrud;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Penggunaan: zrudc <file.zrud> [-o <output>]\n";
        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputFile = "out.c";

    for (int i = 2; i < argc; i++) {
        if (std::string(argv[i]) == "-o" && i + 1 < argc) {
            outputFile = argv[++i];
        }
    }

    std::ifstream in(inputFile);
    if (!in) {
        std::cerr << "Error: Tidak bisa membuka file " << inputFile << "\n";
        return 1;
    }

    std::string source((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.scanTokens();

    for (const auto& tok : tokens) {
        if (tok.type == TokenType::Error) {
            std::cerr << "Error leksikal baris " << tok.line << ": " << tok.lexeme << "\n";
            return 1;
        }
    }

    Parser parser(tokens);
    std::vector<StmtPtr> statements;
    try {
        statements = parser.parse();
    } catch (const std::exception& e) {
        std::cerr << "Error parse: " << e.what() << "\n";
        return 1;
    }

    std::ofstream out(outputFile);
    if (!out) {
        std::cerr << "Error: Tidak bisa menulis file " << outputFile << "\n";
        return 1;
    }

    CodeGen codegen(out);
    codegen.generate(statements);

    std::cout << "Kode C dihasilkan ke " << outputFile << "\n";
    std::cout << "Compile dengan: g++ " << outputFile << " -o " << inputFile.substr(0, inputFile.find_last_of('.')) << "\n";
    return 0;
}
