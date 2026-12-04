// src/skills/dep_graph.cpp — YOU IMPLEMENT. Spec §6.2.

#include "skills/dep_graph.h"
#include <algorithm>
#include <unordered_set>

bool DepGraph::add_node(const std::string& name) {
    if(has_node(name)){ //no duplicates
        return false;
    }
    else{
        requires_[name] = {}; //create node
        return true;
    }
}

bool DepGraph::add_edge(const std::string& from, const std::string& to) {
    if(!has_node(from)){ //no missing source node
        return false;
    }
    else {
        for (const std::string& requirement : requires_[from]) { //be lookin for duplicate edges
            if(requirement == to){
                return false;
            }
        }
        requires_[from].push_back(to); //update maps
        required_by_[to].push_back(from);
        return true;
    }
}

bool DepGraph::has_node(const std::string& name) const {
    if(requires_.count(name)){ //checks if node exists and returns based on that
    return true;
    }
    else{
        return false;
    }
}

std::size_t DepGraph::node_count() const noexcept {
    return requires_.size(); //returns the count of nodes
}

const std::vector<std::string>& DepGraph::requirements(const std::string& name) const {
static const std::vector<std::string> kNone;
auto it = requires_.find(name);
if(it == requires_.end()){ //check if it exists
    return kNone;
}
else{
    return it->second; //return the vector of requirements
}
}

bool DepGraph::order_from(const std::string& root, std::vector<std::string>* out,
                          std::string* error) const {
if(!has_node(root)){ //if root DNE, return error 
    *error = "unknown: " + root;
    return false;
}
std::unordered_map<std::string, int> color; //track nodes colors (0, 1, 2)
std::vector<std::string> path; //store currently explored nodes
out->clear(); //clear output vector
return dfs(root, color, path, out, error); // call the helper function in .h
}

bool DepGraph::dfs(const std::string& node, std::unordered_map<std::string, int>& color,
    std::vector<std::string>& path, std::vector<std::string>* out,
    std::string* error) const {
        color[node] = 1; //set current node to gray
        path.push_back(node); //set node to path vector
        for (const std::string& req : requirements(node)) { //loop through requirements
            if(!has_node(req)){ //if missing node, errors
               *error = "missing: " + req + " (required by " + node + ")";
               return false;
            }
            if(color[req] == 1){ //detects if we hit a node we explored
                *error = "cycle: "; //initialize error
                bool in_cycle = false; //sets if its in cycle to false
                for (const std::string& entry : path) { //goes through all strings in path & checks if its in cycle
                    if (entry == req){
                        in_cycle = true;
                }
                    if (in_cycle == true){
                        *error += entry + " -> ";
                }
            }
            *error += req;
            return false;
        }  
    if(color[req] == 0){ //check if white
        if(!dfs(req, color, path, out, error)){ //run dfs
            return false; //return false if dfs returns false as well
            }
        }
    }
    color[node] = 2;
    path.pop_back();
    out->push_back(node);
    return true;
}

std::vector<std::string> DepGraph::dependents(const std::string& name) const {
std::vector<std::string>result;
std::vector<std::string>current;
std::unordered_set<std::string>seen;
seen.insert(name); //insert name into seen
current.push_back(name); //put name behind current
while(!current.empty()){ //check if the vector is not empty
    std::vector<std::string> next;
    for(const std::string& node : current){ //explore all them levels
        auto it = required_by_.find(node); //find dependents of node
         if(it == required_by_.end()){
           continue; //skip w/ no dependencies
        }
        for(const std::string& dependent : it->second){ //checking unvisited nodes, marking as visited, adding them to next level
            if(seen.count(dependent) == 0){
                seen.insert(dependent);
                next.push_back(dependent);
            }
    }
}
    std::sort(next.begin(), next.end()); //sort alphabetically
    for(const std::string& word : next) {
        result.push_back(word);
    }
    current = next; //next level
}
return result;
}