//
//  backward_chaining.h
//  AI assignment2
//
//  Created by David Sovann on 17/10/2025.
//

#ifndef BACKWARD_CHAINING_H
#define BACKWARD_CHAINING_H

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

/*
 enumeraction is to define a set of named values:
 FACT: is a simple fact
 CONJUNCTION_RULE: is a conjunction (AND) rule "A and B"
 DISJUNCTION_RULE: is a disjunction(OR) rule "A or B"
 */
enum class RuleType
{
    FACT,
    CONJUNCTION_RULE,
    DISJUNCTION_RULE,
};

/*
 Rule struct define:
 type: is the rule of type(FACT, CONJUNCTION_RULE, DISJUNCTION_RULE)
 premises: is a vector of string repersenting the premises of the rule
 conclusion: is a string representing the conclusion of the rule
 */
struct Rule
{
    RuleType type;
    vector<string> premises;
    string conclusion;
    
    Rule(RuleType t, const vector<string>& p, const string& c ) : type(t), premises(p), conclusion(c) {}
};

/*
 BackwardChainingSystem class with private and public members:
 kb: is the knowledge base that store all the rule
 known_facts: is a set of known facts in knowlegde base
 visited: is a set of univisited facts during traversal to avoid inifinite loops
 max_depth: is the maximum allowed depth for traversing the rules
 */
class BackwardChainingSystem
{
private:
    vector<Rule> kb; //Knowledge Base
    unordered_set<string> known_facts; // Known facts in KB
    unordered_set<string> visited; // Unvisited facts during traversal
    int max_depth; // Maximum allowed depth for traversing the rules
    
    Rule parseRule( const string& input); // used to prase rules from input strings
    bool prove ( const string& goal, int depth); // prove goals using backward chaining
    
public:
    BackwardChainingSystem (int maxDepth = 100); // The constructor initializes a new knowlegde base with miximum depth
    void addToKB (const string& input); // Add a rule to the knowledge base based on the input string
    string query (const string& goal); // queries the knowledge base with a given goal and return the result or empty if no result found
    void interactiveMode(); // allow user to ask questions about the fact in KB and receive answers
    void clearKB(); // clears all rule from the KB 
};

#endif
