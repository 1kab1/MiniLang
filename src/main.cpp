#include "Lexer.hpp"
#include "Parser.hpp"
#include "Evaluator.hpp"
#include "AstPrinter.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
int main(int argc,char** argv) {
    try {
        bool ast=false; std::string path;
        for(int i=1;i<argc;++i) {
            std::string arg=argv[i];
            if(arg=="--ast") ast=true;
            else if(path.empty()) path=arg;
            else throw std::runtime_error("Usage: minilang [--ast] [file]");
        }
        std::ostringstream buffer;
        if(path.empty()) buffer << std::cin.rdbuf();
        else { std::ifstream file(path); if(!file) throw std::runtime_error("Cannot open: "+path); buffer << file.rdbuf(); }
        auto source=buffer.str();
        auto program=Parser(Lexer(source).tokenize()).parse();
        if(ast) { AstPrinter printer; for(const auto& e:program) std::cout << printer.print(*e) << '\n'; }
        else { Evaluator evaluator(std::cout); evaluator.execute(program); }
    } catch(const std::exception& e) { std::cerr << "Error: " << e.what() << '\n'; return 1; }
}
