#include <iostream>
#include <string>

bool match_here(std::size_t in ,const std::string& input_line, const std::string& pattern){
    bool match=1;
    for(size_t c=0 ; c<pattern.size(); ++c, ++in){
        if(in==input_line.size()){
            match = pattern[c]=='$';
            break;
        }
        if(pattern[c]=='.'){
            continue;
        }else if(pattern[c]=='\\'){
            if(pattern[c+1]=='d')
                match = isdigit(input_line[in]);
            else if(pattern[c+1]=='w')
                match = (isalnum(input_line[in]) | input_line[in] == '_');
            else
                throw std::runtime_error("Unhandled pattern " + pattern);
            ++c;
        }else if(pattern[c]=='['){
            size_t e = pattern.find(']',c);
            size_t s = e-c+1;

            if(pattern[c+1]=='^'){
                match = pattern.substr(c+2,s-3).find_first_of(input_line[in]) == std::string::npos;
            }else{
                match = pattern.substr(c+1,s-2).find_first_of(input_line[in]) != std::string::npos;
            }
            c=e;
        }else if(pattern[c]=='+'){
            char p = pattern[c-1];
            size_t tempIn = in;
            while(input_line[tempIn++]==p || (p=='.' && tempIn<input_line.size())){
                match = match_here(tempIn,input_line,pattern.substr(c+1));
                if(match) return match;
            }
            match=1;
            in--;
        }else if(pattern[c]=='(' && pattern.find('|',c) != std::string::npos){
            std::string subpattern1 = pattern.substr(c+1, pattern.find('|',c) - c - 1);
            std::string subpattern2 = pattern.substr(pattern.find('|',c) + 1, pattern.find(')',c) - pattern.find('|',c) - 1);
            return match_here(in,input_line, subpattern1) || match_here(in,input_line, subpattern2);
        }else if(pattern[c]=='(' || pattern[c]==')'){
            in--;
            continue;
        }
        else{
            match = pattern[c] == input_line[in];
        }
        if(c+1<pattern.size() && pattern[c+1]=='?'){
            if(!match){
                match=1;
                in--;
            }
            c++;
        }
        if(!match) break;
    }
    return match;
}

bool match_pattern(const std::string& input_line, const std::string& pattern) {
    if(pattern[0]=='^')
        return match_here(0, input_line, pattern.substr(1));
    for(size_t i=0;i<input_line.size(); ++i){
        if(match_here(i, input_line, pattern))
            return 1;
    }
    return 0;
}

int main(int argc, char* argv[]) {
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    // You can use print statements as follows for debugging, they'll be visible when running tests.
    std::cerr << "Logs from your program will appear here" << std::endl;

    if (argc != 3) {
        std::cerr << "Expected two arguments" << std::endl;
        return 1;
    }

    std::string flag = argv[1];
    std::string pattern = argv[2];

    if (flag != "-E") {
        std::cerr << "Expected first argument to be '-E'" << std::endl;
        return 1;
    }

    std::string input_line;
    std::getline(std::cin, input_line);

    try {
        if (match_pattern(input_line, pattern)) {
            return 0;
        } else {
            return 1;
        }
    } catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
