//
//  backward_chaining.cpp
//  AI assignment2
//
//  Created by David Sovann on 17/10/2025.
//

#include "backward_chaining.h"
#include <iostream>
#include <sstream>
#include <algorithm>

using namespace std;
/* it allowed maximum depth for traversing rules and and assigns it to the max_depth private member variable*/
BackwardChainingSystem::BackwardChainingSystem(int maxDepth) : max_depth(maxDepth) {}

/*
 pareseRule is used to parese a rule from an input string
 first it craete a copy of the input string and removes all spaces
 */
Rule BackwardChainingSystem::parseRule(const string& input)
{
    string clean_input = input;
    
    //Remove space for parsing
    clean_input.erase(remove(clean_input.begin(), clean_input.end(), ' '), clean_input.end() );
    
    /*Handle direct fact
     It check if the input string is a direct fact, not an implication or disjunction rule
     If it is then create new Rule obj with type FACT, empty premises and input string as conclusion and return it
     */
    if (clean_input.find("=>") == string::npos &&
        clean_input.find('^') == string::npos &&
        clean_input.find('v') == string::npos)
    {
        return Rule(RuleType::FACT, {}, clean_input);
    }
    
    /*Handle implication rules
     if it find the position of => symbol and extracts the premises and conclusion string
     */
    if(clean_input.find("=>") != string::npos)
    {
        size_t arrow_pos = clean_input.find("=>");
        string premise_str = clean_input.substr(0, arrow_pos);
        string conclusion = clean_input.substr(arrow_pos +2);
        
        /*Check if premis uses conjunction (^)
         If so then the function create a new vector to hold the premises and uses a stringstream to split them from the input string
         Then it return a new Rule obj with typr CONJUNCTION_RULE, the premises vector and the conclusion
         */
        if (premise_str.find('^') != string::npos)
        {
            vector<string> premises;
            stringstream ss(premise_str);
            string premise;
            
            while(getline(ss, premise, '^'))
            {
                if(!premise.empty())
                {
                    premises.push_back(premise);
                }
            }
            return Rule(RuleType::CONJUNCTION_RULE, premises, conclusion);
        }
        
        //Check if premise use disjunction(v)
        else if (premise_str.find('v') != string::npos)
        {
            vector<string> premises;
            stringstream ss(premise_str);
            string premise;
            
            while(getline (ss, premise, 'v'))
            {
                if (!premise.empty())
                {
                    premises.push_back(premise);
                }
            }
            return Rule(RuleType::DISJUNCTION_RULE, premises, conclusion);
        }
        
        /*Signle premise rule do not contain ^ or v ( do as conjunction with one premise)
         It will return a new RULE obj with type CONJUNCTION_RULE, containing only the premise string
         */
        else
        {
            return Rule(RuleType::CONJUNCTION_RULE, {premise_str}, conclusion);
            
        }
    }
    
    //If we cannot parse, return as fact new RULE obj with type FACT, empty premises and the input string as conclution
    return Rule(RuleType::FACT, {}, clean_input);
}

/*
 addToKB is used to add a new rule to KB
 first it check if the input string is empty or contain "nil", then return if so
 
 it then calls the parseRule function to parse the input string into new Rule obj and add it to knowledge base(kb)
 If the parsed rule has type FACT, it also inserts the conclusion of this rule into the set of known facts (known_facts)
 */
void BackwardChainingSystem::addToKB(const string& input)
{
    if (input == "nil" || input.empty())
    {
        return;
    }
    
    Rule rule = parseRule(input);
    kb.push_back(rule);
    
    if(rule.type == RuleType::FACT)
    {
        known_facts.insert(rule.conclusion);
    }
}

/*
 The prove function is used to prove a given goal in the KB
 first checks if the current depth exceeds the maximum allowed depth for traversing rules, if so it return false immediately
 it then check if the goal has already been visited during traversal to avoid infinite loop, and insert it into the set of visited facts (visited) if not
 */
bool BackwardChainingSystem::prove(const string& goal, int depth)
{
    if (depth > max_depth)
    {
        return false;
    }
    
    //Check for cycles
    /*if (visited.find(goal) != visited.end())
    {
        return false;
    }
    
    visited.insert(goal);*/
    
    /*Base case: goal is a known fact, check if the goal has already been insert into the set of known fact, if so then it returns true immediately*/
    if(known_facts.find(goal) != known_facts.end())
    {
        return true;
    }
    
    /*Find all rules that can derive this goal
     The function iterates over all rules in the KB and check if they can derive the given goal, if the conjunction rule is found:
     then it call prove recursively for each premise with increased depth, checking if all premises are provable, if so it return true
     if a disjunction rule is found, then it prove recursively for each premise with increased depth, and returning ture if premise is provable
     
     */
    for(const auto& rule : kb)
    {
        if (rule.type != RuleType::FACT && rule.conclusion == goal)
        {
            if (rule.type == RuleType::CONJUNCTION_RULE)
            {
                //All premises must be true
                bool all_prove = true;
                for(const auto& premise : rule.premises)
                {
                    if (!prove(premise, depth + 1))
                    {
                        all_prove = false;
                        break;
                    }
                }
                if (all_prove)
                {
                    return true;
                }
            }
            
            else if (rule.type == RuleType::DISJUNCTION_RULE)
            {
                for( const auto& premise : rule.premises)
                {
                    if(prove(premise,depth +1))
                    {
                        return true;
                    }
                }
            }
        }
    }
    /* if no rules can derive the goal then return false*/
    return false;
}


string BackwardChainingSystem::query(const string& goal)
{
    visited.clear();
    return prove(goal, 0) ? "yes" : "no";
}

void BackwardChainingSystem::interactiveMode()
{
    cout << "reasoning>> This is an extended propositional backward chaining" << endl;
    cout << "reasoning>> system. Your knowledge base can only accept" << endl;
    cout << "reasoning>> facts like" << endl;
    cout << "reasoning>> P1^P2^...^Pk=>P, or" << endl;
    cout << "reasoning>> P1vP2v...vPk=>P, or" << endl;
    cout << "reasoning>> P." << endl;
    cout << "reasoning>> Now please input your knowledge base! When you finish" << endl;
    cout << "reasoning>> your input, just type nil!" << endl;
    
    //Input knowledge base
    string user_input;
    while(true)
    {
        cout << "reasoning>>";
        getline(cin, user_input);
        
        if(user_input == "nil")
        {
            break;
        }
        
        addToKB(user_input);
    }
    cout << "reasoning>> You have finished your input. Now you can test your system!" << endl;
    
    //Query processing
    while(true)
    {
        cout << "reasoning>>";
        getline(cin, user_input);
        
        if(user_input == "quit")
        {
            break;
        }
        else if (!user_input.empty() && user_input.back() == '?')
        {
            string goal = user_input.substr(0, user_input.length() -1);
            
            //Remove trailing spaces
            goal.erase(0, goal.find_first_not_of(""));
            goal.erase(goal.find_last_not_of ("") +1);
            
            string result = query(goal);
            cout << "reasoning>>" << result << endl;
        }
        else
        {
            cout << "reasoning>> Please enter queries in the format: Goal?" << endl;
        }
    }
}

void BackwardChainingSystem::clearKB()
{
    kb.clear();
    known_facts.clear();
    visited.clear();
}
