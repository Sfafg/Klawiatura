#line 1 "/home/slawek/dev/Klawiatura/test/layout_config/compiler/ConfigCompiler.cpp"

#include <string_view>
#include <string>
#include <regex>
#include <vector>
#include <ostream>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <set>

enum class RuleType;
struct Node {
    RuleType type = (RuleType)0;
    Node *parent = nullptr;
    Node **children = nullptr;
    int childrenCount = 0;
    std::string_view sourceCodeView;

    Node(RuleType type, const std::vector<Node *> &children_, const std::string_view &sourceCodeView)
        : type(type), sourceCodeView(sourceCodeView) {

        std::vector<Node *> children;
        for (int i = 0; i < children_.size(); i++) {
            if (children_[i]->type != type) children.push_back(children_[i]);
            else {
                for (int j = 0; j < children_[i]->childrenCount; j++) children.push_back(children_[i]->children[j]);
            }
        }

        childrenCount = children.size();
        this->children = new Node *[childrenCount];

        for (int i = 0; i < childrenCount; i++) {
            this->children[i] = children[i];
            this->children[i]->parent = this;
        }
    }
    const std::vector<Node *> GetChildren(const std::vector<RuleType> &ruleTypes) const {
        std::vector<Node *> n;
        for (int i = 0; i < childrenCount; i++) {
            bool inside = false;
            for (int j = 0; j < ruleTypes.size(); j++) {
                if (children[i]->type == ruleTypes[j]) {
                    inside = true;
                    break;
                }
            }
            if (inside) n.push_back(children[i]);
        }
        return n;
    }
    const std::vector<Node *> GetChildren() const {
        std::vector<Node *> n;
        for (int i = 0; i < childrenCount; i++) n.push_back(children[i]);

        return n;
    }
};

extern const char *ruleTypeNames[];
std::string_view trim(std::string_view sv) {
    while (!sv.empty() && std::isspace(static_cast<unsigned char>(sv.front()))) sv.remove_prefix(1);
    while (!sv.empty() && std::isspace(static_cast<unsigned char>(sv.back()))) sv.remove_suffix(1);
    return sv;
}
std::ostream &operator<<(std::ostream &os, const Node &node) {
    static int indent = 0;

    os << std::string(indent * 3, ' ') << ruleTypeNames[(int)node.type];
    if ((int)node.type != 0) os << " <" << trim(node.sourceCodeView) << ">";
    os << "\n";

    indent++;
    for (int i = 0; i < node.childrenCount; i++) os << *node.children[i];
    indent--;

    return os;
}

int get_line_number(std::string_view source, std::string_view::iterator it)
{
    int line = 1;

    for (auto current = source.begin(); current != it; ++current) {
        if (*current == '\n')
            ++line;
    }

    return line + line!=1;
}
std::string Join(const std::vector<std::string> &list, const char *separator = "", bool separateLast = true){
    std::string str;
    if (list.size() == 0) return str;
    for (int i = 0; i < list.size() - 1; i++) str += list[i] + separator;
    str += list[list.size() - 1];
    if (separateLast) str += separator;
    return str;
}


template <typename F> auto Transform(const std::vector<Node *> &list, F &&f) {
    using U = std::string;
    std::vector<U> l;
    for (auto &i : list) l.emplace_back(f(i));
    return l;
}

enum class RuleType {
    	Root,
	SideDeclaration,
	LayerBlock,
	LayerDeclaration,
	LayerLayout,
	FunctionDeclaration,
	FunctionBlock,
	Function,
	Behaviours,
	Behaviour,
	OP_Assign,
	SC_Hash,
	SC_LCurly,
	SC_RCurly,
	SC_LSquare,
	SC_RSquare,
	SC_Colon,
	Identifire,
	KeyFunction,
	CodeBlock,

};

const char * ruleTypeNames[] = {
    	"Root",
	"SideDeclaration",
	"LayerBlock",
	"LayerDeclaration",
	"LayerLayout",
	"FunctionDeclaration",
	"FunctionBlock",
	"Function",
	"Behaviours",
	"Behaviour",
	"OP_Assign",
	"SC_Hash",
	"SC_LCurly",
	"SC_RCurly",
	"SC_LSquare",
	"SC_RSquare",
	"SC_Colon",
	"Identifire",
	"KeyFunction",
	"CodeBlock",

};

Node *TryParseRoot(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseSideDeclaration(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseLayerBlock(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseLayerDeclaration(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseLayerLayout(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseFunctionDeclaration(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseFunctionBlock(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseFunction(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseBehaviours(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseBehaviour(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseOP_Assign(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseSC_Hash(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseSC_LCurly(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseSC_RCurly(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseSC_LSquare(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseSC_RSquare(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseSC_Colon(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseIdentifire(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseKeyFunction(const std::string_view &, std::string*, std::string_view::iterator *);
Node *TryParseCodeBlock(const std::string_view &, std::string*, std::string_view::iterator *);


std::string TryGenerateCodeRoot(const Node &);
std::string TryGenerateCodeSideDeclaration(const Node &);
std::string TryGenerateCodeLayerBlock(const Node &);
std::string TryGenerateCodeLayerDeclaration(const Node &);
std::string TryGenerateCodeLayerLayout(const Node &);
std::string TryGenerateCodeFunctionDeclaration(const Node &);
std::string TryGenerateCodeFunctionBlock(const Node &);
std::string TryGenerateCodeFunction(const Node &);
std::string TryGenerateCodeBehaviours(const Node &);
std::string TryGenerateCodeBehaviour(const Node &);
std::string TryGenerateCodeOP_Assign(const Node &);
std::string TryGenerateCodeSC_Hash(const Node &);
std::string TryGenerateCodeSC_LCurly(const Node &);
std::string TryGenerateCodeSC_RCurly(const Node &);
std::string TryGenerateCodeSC_LSquare(const Node &);
std::string TryGenerateCodeSC_RSquare(const Node &);
std::string TryGenerateCodeSC_Colon(const Node &);
std::string TryGenerateCodeIdentifire(const Node &);
std::string TryGenerateCodeKeyFunction(const Node &);
std::string TryGenerateCodeCodeBlock(const Node &);


typedef Node *(*TryParse_T)(const std::string_view &, std::string*, std::string_view::iterator *);
const TryParse_T tryParseRules[]={
	TryParseRoot,
	TryParseSideDeclaration,
	TryParseLayerBlock,
	TryParseLayerDeclaration,
	TryParseLayerLayout,
	TryParseFunctionDeclaration,
	TryParseFunctionBlock,
	TryParseFunction,
	TryParseBehaviours,
	TryParseBehaviour,
	TryParseOP_Assign,
	TryParseSC_Hash,
	TryParseSC_LCurly,
	TryParseSC_RCurly,
	TryParseSC_LSquare,
	TryParseSC_RSquare,
	TryParseSC_Colon,
	TryParseIdentifire,
	TryParseKeyFunction,
	TryParseCodeBlock,

};

typedef std::string (*TryGenerateCode_T)(const Node &);
const TryGenerateCode_T tryGenerateCodeRules[]={
	TryGenerateCodeRoot,
	TryGenerateCodeSideDeclaration,
	TryGenerateCodeLayerBlock,
	TryGenerateCodeLayerDeclaration,
	TryGenerateCodeLayerLayout,
	TryGenerateCodeFunctionDeclaration,
	TryGenerateCodeFunctionBlock,
	TryGenerateCodeFunction,
	TryGenerateCodeBehaviours,
	TryGenerateCodeBehaviour,
	TryGenerateCodeOP_Assign,
	TryGenerateCodeSC_Hash,
	TryGenerateCodeSC_LCurly,
	TryGenerateCodeSC_RCurly,
	TryGenerateCodeSC_LSquare,
	TryGenerateCodeSC_RSquare,
	TryGenerateCodeSC_Colon,
	TryGenerateCodeIdentifire,
	TryGenerateCodeKeyFunction,
	TryGenerateCodeCodeBlock,

};

inline Node *TryParse(const std::string_view &sourceCode,std::string* error, std::string_view::iterator *sourceIt, RuleType ruleType) {
    return tryParseRules[(int)ruleType](sourceCode, error, sourceIt);
}

inline std::string TryGenerateCode(const Node &node) { return tryGenerateCodeRules[(int)node.type](node); }

inline void SkipWhiteCharacters(const std::string_view &sourceCode, std::string_view::iterator *it) {
    std::match_results<std::string_view::iterator> match;
    std::string_view sv(*it, sourceCode.end());
    static std::regex pattern("[\t\n ]*");

    if (!std::regex_search(sv.begin(), sv.end(), match, pattern, std::regex_constants::match_continuous)) return;

    *it += match.length();
}

inline Node *Add(std::vector<Node *> &children, Node *node) {
    if (!node) return node;
    children.push_back(node);
    return node;
}

 
inline Node *TryParseRoot(const std::string_view &sourceCode,std::string* error, std::string_view::iterator *it)
{
    std::string_view::iterator copy = *it;
    std::vector<Node *> children;
    std::string e;
    
	if(
Add(children, TryParseFunctionDeclaration(sourceCode, &e, it)) && Add(children, TryParseSideDeclaration(sourceCode, &e, it)) && Add(children, TryParseSideDeclaration(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;




    if(e.size()!=0) *error = e;
    *it = copy;
    return nullptr;
success:
    if (e.size() != 0 && *it < sourceCode.end()) *error = e;
    return new Node(RuleType::Root, children, std::string_view(copy, *it));
}
 
inline Node *TryParseSideDeclaration(const std::string_view &sourceCode,std::string* error, std::string_view::iterator *it)
{
    std::string_view::iterator copy = *it;
    std::vector<Node *> children;
    std::string e;
    
	if(
Add(children, TryParseSC_Hash(sourceCode, &e, it)) && Add(children, TryParseIdentifire(sourceCode, &e, it)) && Add(children, TryParseLayerBlock(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;




    if(e.size()!=0) *error = e;
    *it = copy;
    return nullptr;
success:
    if (e.size() != 0 && *it < sourceCode.end()) *error = e;
    return new Node(RuleType::SideDeclaration, children, std::string_view(copy, *it));
}
 
inline Node *TryParseLayerBlock(const std::string_view &sourceCode,std::string* error, std::string_view::iterator *it)
{
    std::string_view::iterator copy = *it;
    std::vector<Node *> children;
    std::string e;
    
	if(
Add(children, TryParseLayerDeclaration(sourceCode, &e, it)) && Add(children, TryParseLayerBlock(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;

	if(
Add(children, TryParseLayerDeclaration(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;




    if(e.size()!=0) *error = e;
    *it = copy;
    return nullptr;
success:
    if (e.size() != 0 && *it < sourceCode.end()) *error = e;
    return new Node(RuleType::LayerBlock, children, std::string_view(copy, *it));
}
 
inline Node *TryParseLayerDeclaration(const std::string_view &sourceCode,std::string* error, std::string_view::iterator *it)
{
    std::string_view::iterator copy = *it;
    std::vector<Node *> children;
    std::string e;
    
	if(
Add(children, TryParseSC_Hash(sourceCode, &e, it)) && Add(children, TryParseSC_Hash(sourceCode, &e, it)) && Add(children, TryParseIdentifire(sourceCode, &e, it)) && Add(children, TryParseLayerLayout(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;




    if(e.size()!=0) *error = e;
    *it = copy;
    return nullptr;
success:
    if (e.size() != 0 && *it < sourceCode.end()) *error = e;
    return new Node(RuleType::LayerDeclaration, children, std::string_view(copy, *it));
}
 
inline Node *TryParseLayerLayout(const std::string_view &sourceCode,std::string* error, std::string_view::iterator *it)
{
    std::string_view::iterator copy = *it;
    std::vector<Node *> children;
    std::string e;
    
	if(
Add(children, TryParseKeyFunction(sourceCode, &e, it)) && Add(children, TryParseLayerLayout(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;

	if(
Add(children, TryParseKeyFunction(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;




    if(e.size()!=0) *error = e;
    *it = copy;
    return nullptr;
success:
    if (e.size() != 0 && *it < sourceCode.end()) *error = e;
    return new Node(RuleType::LayerLayout, children, std::string_view(copy, *it));
}
 
inline Node *TryParseFunctionDeclaration(const std::string_view &sourceCode,std::string* error, std::string_view::iterator *it)
{
    std::string_view::iterator copy = *it;
    std::vector<Node *> children;
    std::string e;
    
	if(
Add(children, TryParseSC_Hash(sourceCode, &e, it)) && Add(children, TryParseIdentifire(sourceCode, &e, it)) && Add(children, TryParseFunctionBlock(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;




    if(e.size()!=0) *error = e;
    *it = copy;
    return nullptr;
success:
    if (e.size() != 0 && *it < sourceCode.end()) *error = e;
    return new Node(RuleType::FunctionDeclaration, children, std::string_view(copy, *it));
}
 
inline Node *TryParseFunctionBlock(const std::string_view &sourceCode,std::string* error, std::string_view::iterator *it)
{
    std::string_view::iterator copy = *it;
    std::vector<Node *> children;
    std::string e;
    
	if(
Add(children, TryParseFunction(sourceCode, &e, it)) && Add(children, TryParseFunctionBlock(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;

	if(
Add(children, TryParseFunction(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;




    if(e.size()!=0) *error = e;
    *it = copy;
    return nullptr;
success:
    if (e.size() != 0 && *it < sourceCode.end()) *error = e;
    return new Node(RuleType::FunctionBlock, children, std::string_view(copy, *it));
}
 
inline Node *TryParseFunction(const std::string_view &sourceCode,std::string* error, std::string_view::iterator *it)
{
    std::string_view::iterator copy = *it;
    std::vector<Node *> children;
    std::string e;
    
	if(
Add(children, TryParseIdentifire(sourceCode, &e, it)) && Add(children, TryParseOP_Assign(sourceCode, &e, it)) && Add(children, TryParseSC_LCurly(sourceCode, &e, it)) && Add(children, TryParseBehaviours(sourceCode, &e, it)) && Add(children, TryParseSC_RCurly(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;




    if(e.size()!=0) *error = e;
    *it = copy;
    return nullptr;
success:
    if (e.size() != 0 && *it < sourceCode.end()) *error = e;
    return new Node(RuleType::Function, children, std::string_view(copy, *it));
}
 
inline Node *TryParseBehaviours(const std::string_view &sourceCode,std::string* error, std::string_view::iterator *it)
{
    std::string_view::iterator copy = *it;
    std::vector<Node *> children;
    std::string e;
    
	if(
Add(children, TryParseBehaviour(sourceCode, &e, it)) && Add(children, TryParseBehaviours(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;

	if(
Add(children, TryParseBehaviour(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;




    if(e.size()!=0) *error = e;
    *it = copy;
    return nullptr;
success:
    if (e.size() != 0 && *it < sourceCode.end()) *error = e;
    return new Node(RuleType::Behaviours, children, std::string_view(copy, *it));
}
 
inline Node *TryParseBehaviour(const std::string_view &sourceCode,std::string* error, std::string_view::iterator *it)
{
    std::string_view::iterator copy = *it;
    std::vector<Node *> children;
    std::string e;
    
	if(
Add(children, TryParseIdentifire(sourceCode, &e, it)) && Add(children, TryParseSC_Colon(sourceCode, &e, it)) && Add(children, TryParseCodeBlock(sourceCode, &e, it))
)goto success;
	children.clear();*it=copy;




    if(e.size()!=0) *error = e;
    *it = copy;
    return nullptr;
success:
    if (e.size() != 0 && *it < sourceCode.end()) *error = e;
    return new Node(RuleType::Behaviour, children, std::string_view(copy, *it));
}

inline Node *TryParseOP_Assign(const std::string_view &sourceCode, std::string* error, std::string_view::iterator *it) {
    std::string_view::iterator copy = *it;
    std::match_results<std::string_view::iterator> match;
    std::string_view sv(*it, sourceCode.end());
    static std::regex pattern("=");

    if (!std::regex_search(sv.begin(), sv.end(), match, pattern, std::regex_constants::match_continuous))
    {
        *error = "Couldn't parse OP_Assign at " + std::to_string(get_line_number(sourceCode, *it)); 
        return nullptr;
    }

    *it += match.length();
    SkipWhiteCharacters(sourceCode, it);

    return new Node(RuleType::OP_Assign, {}, std::string_view(copy, copy + match.length()));
}

inline Node *TryParseSC_Hash(const std::string_view &sourceCode, std::string* error, std::string_view::iterator *it) {
    std::string_view::iterator copy = *it;
    std::match_results<std::string_view::iterator> match;
    std::string_view sv(*it, sourceCode.end());
    static std::regex pattern("#");

    if (!std::regex_search(sv.begin(), sv.end(), match, pattern, std::regex_constants::match_continuous))
    {
        *error = "Couldn't parse SC_Hash at " + std::to_string(get_line_number(sourceCode, *it)); 
        return nullptr;
    }

    *it += match.length();
    SkipWhiteCharacters(sourceCode, it);

    return new Node(RuleType::SC_Hash, {}, std::string_view(copy, copy + match.length()));
}

inline Node *TryParseSC_LCurly(const std::string_view &sourceCode, std::string* error, std::string_view::iterator *it) {
    std::string_view::iterator copy = *it;
    std::match_results<std::string_view::iterator> match;
    std::string_view sv(*it, sourceCode.end());
    static std::regex pattern("\\{");

    if (!std::regex_search(sv.begin(), sv.end(), match, pattern, std::regex_constants::match_continuous))
    {
        *error = "Couldn't parse SC_LCurly at " + std::to_string(get_line_number(sourceCode, *it)); 
        return nullptr;
    }

    *it += match.length();
    SkipWhiteCharacters(sourceCode, it);

    return new Node(RuleType::SC_LCurly, {}, std::string_view(copy, copy + match.length()));
}

inline Node *TryParseSC_RCurly(const std::string_view &sourceCode, std::string* error, std::string_view::iterator *it) {
    std::string_view::iterator copy = *it;
    std::match_results<std::string_view::iterator> match;
    std::string_view sv(*it, sourceCode.end());
    static std::regex pattern("\\}");

    if (!std::regex_search(sv.begin(), sv.end(), match, pattern, std::regex_constants::match_continuous))
    {
        *error = "Couldn't parse SC_RCurly at " + std::to_string(get_line_number(sourceCode, *it)); 
        return nullptr;
    }

    *it += match.length();
    SkipWhiteCharacters(sourceCode, it);

    return new Node(RuleType::SC_RCurly, {}, std::string_view(copy, copy + match.length()));
}

inline Node *TryParseSC_LSquare(const std::string_view &sourceCode, std::string* error, std::string_view::iterator *it) {
    std::string_view::iterator copy = *it;
    std::match_results<std::string_view::iterator> match;
    std::string_view sv(*it, sourceCode.end());
    static std::regex pattern("\\[");

    if (!std::regex_search(sv.begin(), sv.end(), match, pattern, std::regex_constants::match_continuous))
    {
        *error = "Couldn't parse SC_LSquare at " + std::to_string(get_line_number(sourceCode, *it)); 
        return nullptr;
    }

    *it += match.length();
    SkipWhiteCharacters(sourceCode, it);

    return new Node(RuleType::SC_LSquare, {}, std::string_view(copy, copy + match.length()));
}

inline Node *TryParseSC_RSquare(const std::string_view &sourceCode, std::string* error, std::string_view::iterator *it) {
    std::string_view::iterator copy = *it;
    std::match_results<std::string_view::iterator> match;
    std::string_view sv(*it, sourceCode.end());
    static std::regex pattern("\\]");

    if (!std::regex_search(sv.begin(), sv.end(), match, pattern, std::regex_constants::match_continuous))
    {
        *error = "Couldn't parse SC_RSquare at " + std::to_string(get_line_number(sourceCode, *it)); 
        return nullptr;
    }

    *it += match.length();
    SkipWhiteCharacters(sourceCode, it);

    return new Node(RuleType::SC_RSquare, {}, std::string_view(copy, copy + match.length()));
}

inline Node *TryParseSC_Colon(const std::string_view &sourceCode, std::string* error, std::string_view::iterator *it) {
    std::string_view::iterator copy = *it;
    std::match_results<std::string_view::iterator> match;
    std::string_view sv(*it, sourceCode.end());
    static std::regex pattern(":");

    if (!std::regex_search(sv.begin(), sv.end(), match, pattern, std::regex_constants::match_continuous))
    {
        *error = "Couldn't parse SC_Colon at " + std::to_string(get_line_number(sourceCode, *it)); 
        return nullptr;
    }

    *it += match.length();
    SkipWhiteCharacters(sourceCode, it);

    return new Node(RuleType::SC_Colon, {}, std::string_view(copy, copy + match.length()));
}

inline Node *TryParseIdentifire(const std::string_view &sourceCode, std::string* error, std::string_view::iterator *it) {
    std::string_view::iterator copy = *it;
    std::match_results<std::string_view::iterator> match;
    std::string_view sv(*it, sourceCode.end());
    static std::regex pattern("[A-Za-z_][A-Za-z_0-9]*");

    if (!std::regex_search(sv.begin(), sv.end(), match, pattern, std::regex_constants::match_continuous))
    {
        *error = "Couldn't parse Identifire at " + std::to_string(get_line_number(sourceCode, *it)); 
        return nullptr;
    }

    *it += match.length();
    SkipWhiteCharacters(sourceCode, it);

    return new Node(RuleType::Identifire, {}, std::string_view(copy, copy + match.length()));
}

inline Node *TryParseKeyFunction(const std::string_view &sourceCode, std::string* error, std::string_view::iterator *it) {
    std::string_view::iterator copy = *it;
    std::match_results<std::string_view::iterator> match;
    std::string_view sv(*it, sourceCode.end());
    static std::regex pattern("[^#\\s]+");

    if (!std::regex_search(sv.begin(), sv.end(), match, pattern, std::regex_constants::match_continuous))
    {
        *error = "Couldn't parse KeyFunction at " + std::to_string(get_line_number(sourceCode, *it)); 
        return nullptr;
    }

    *it += match.length();
    SkipWhiteCharacters(sourceCode, it);

    return new Node(RuleType::KeyFunction, {}, std::string_view(copy, copy + match.length()));
}

inline Node *TryParseCodeBlock(const std::string_view &sourceCode, std::string* error, std::string_view::iterator *it) {
    std::string_view::iterator copy = *it;
    std::match_results<std::string_view::iterator> match;
    std::string_view sv(*it, sourceCode.end());
    static std::regex pattern("[^\n\r\v]+");

    if (!std::regex_search(sv.begin(), sv.end(), match, pattern, std::regex_constants::match_continuous))
    {
        *error = "Couldn't parse CodeBlock at " + std::to_string(get_line_number(sourceCode, *it)); 
        return nullptr;
    }

    *it += match.length();
    SkipWhiteCharacters(sourceCode, it);

    return new Node(RuleType::CodeBlock, {}, std::string_view(copy, copy + match.length()));
}
inline std::string TryGenerateCodeRoot(const Node &node) {
return R"(// __CONFIG__ _BEGIN_ ../KeyFunction.h ExtraFunctions 
)" + std::string(Join(Transform(node.children[0]->children[2]->GetChildren(),[](auto* child){return TryGenerateCode(*(child->children[0]));}), ", ", false)) + R"(
// __CONFIG__ _END_ 

// __CONFIG__ _BEGIN_ ../Keyboard.cpp Layout
// clang-format off
    )" + std::string(TryGenerateCode(*node.children[1])) + R"(
    )" + std::string(TryGenerateCode(*node.children[2])) + R"(
// clang-format on
// __CONFIG__ _END_

// __CONFIG__ _BEGIN_ ../Keyboard.cpp Handling
)" + std::string(TryGenerateCode(*node.children[0])) + R"(
// __CONFIG__ _END_
)";
}
inline std::string TryGenerateCodeSideDeclaration(const Node &node) {
return R"(// )" + std::string(TryGenerateCode(*node.children[1])) + R"( Keyboard
    {
)" + std::string(TryGenerateCode(*node.children[2])) + R"(
    },)";
}
inline std::string TryGenerateCodeLayerBlock(const Node &node) {
return R"()" + std::string(Join(Transform(node.GetChildren(),[](auto* child){return TryGenerateCode(*child);}), "\n", false)) + R"()";
}
inline std::string TryGenerateCodeLayerDeclaration(const Node &node) {
return R"(        // )" + std::string(TryGenerateCode(*node.children[2])) + R"(
        {)" + std::string(TryGenerateCode(*node.children[3])) + R"(},)";
}
inline std::string TryGenerateCodeLayerLayout(const Node &node) {
return R"()" + std::string(Join(Transform(node.GetChildren(),[](auto* child){return TryGenerateCode(*child);}), ", ", false)) + R"()";
}
inline std::string TryGenerateCodeFunctionDeclaration(const Node &node) {
return R"()" + std::string(TryGenerateCode(*node.children[2])) + R"()";
}
inline std::string TryGenerateCodeFunctionBlock(const Node &node) {
return R"()" + std::string(Join(Transform(node.GetChildren(), [](auto* child){return TryGenerateCode(*child);}))) + R"()";
}
inline std::string TryGenerateCodeFunction(const Node &node) {
return R"(      case KeyFunction::)" + std::string(TryGenerateCode(*node.children[0])) + R"(:{
        )" + std::string(TryGenerateCode(*node.children[3])) + R"(
        break;
    })";
}
inline std::string TryGenerateCodeBehaviours(const Node &node) {
return R"(  if(false){})" + std::string(Join(Transform(node.GetChildren(),[](auto* child){return TryGenerateCode(*child);}), "\n ", false)) + R"()";
}
inline std::string TryGenerateCodeBehaviour(const Node &node) {
return R"(      else if()" + std::string(TryGenerateCode(*node.children[0])) + R"(){
        )" + std::string(TryGenerateCode(*node.children[2])) + R"(
    })";
}
inline std::string TryGenerateCodeOP_Assign(const Node &node) {
return R"()";
}
inline std::string TryGenerateCodeSC_Hash(const Node &node) {
return R"()";
}
inline std::string TryGenerateCodeSC_LCurly(const Node &node) {
return R"()";
}
inline std::string TryGenerateCodeSC_RCurly(const Node &node) {
return R"()";
}
inline std::string TryGenerateCodeSC_LSquare(const Node &node) {
return R"()";
}
inline std::string TryGenerateCodeSC_RSquare(const Node &node) {
return R"()";
}
inline std::string TryGenerateCodeSC_Colon(const Node &node) {
return R"()";
}
inline std::string TryGenerateCodeIdentifire(const Node &node) {
return R"()" + std::string(node.sourceCodeView) + R"()";
}
inline std::string TryGenerateCodeKeyFunction(const Node &node) {
return R"()" + std::string((node.sourceCodeView[0] >= '0' && node.sourceCodeView[0] <= '9' ? "_" : "")+ std::string(node.sourceCodeView)) + R"()";
}
inline std::string TryGenerateCodeCodeBlock(const Node &node) {
return R"()" + std::string(node.sourceCodeView) + R"()";
}



namespace fs = std::filesystem;

std::string ReadSourceCode(const char *sourceFilePath) {
    std::ifstream sourceFile(sourceFilePath);
    if (!sourceFile.is_open()) {
        std::cerr << "Failed to open file";
        return std::string();
    }

    std::stringstream ss;
    ss << sourceFile.rdbuf();
    return ss.str();
}

void WriteOutputCode(const char *outputFilePath, const std::string &output) {
    std::ofstream outputFile(outputFilePath);
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open file";
        return;
    }
    outputFile << output;
}

int main(int argc, char **argv) {
    fs::path srcPath = "/home/slawek/dev/Compiler/tests/Source.txt";
    if (argc == 2) 
        srcPath = argv[1];
    

    std::string sourceCode = ReadSourceCode(srcPath.c_str());
    if (sourceCode.size() == 0) {
        std::cout << "File invalid or empty\n";
        return 1;
    }
    std::string_view sv(sourceCode.begin(), sourceCode.end());
    std::string_view::iterator sourceIt = sv.begin();
    std::string error;
    Node *root = TryParseRoot(sv, &error,&sourceIt);
    std::cout << error << (error.size() > 0 ? "\n" : "");
    if(error.size()!=0) return 1;
    if (!root) {
        std::cout << "Failed to parse root\n";
        return 1;
    }

    WriteOutputCode(srcPath.replace_extension(".cpp").c_str(), TryGenerateCode(*root));
}
