// src/memory/context_builder.cpp — YOU IMPLEMENT. Spec §4.4.

#include "memory/context_builder.h"
#include "util/min_heap.h"

ContextPlan select_context(const std::vector<ContextItem>& items,
                           std::size_t budget, std::size_t keep_recent) {
MinHeap<std::pair<int, std::size_t>> heap; //heap variable creation
std::vector<bool> keep(items.size(), true); //variable to keep everything
ContextPlan plan; // Stores the final context selection results

for(std::size_t i = 0; i < items.size(); i++) { //go through whole items vector and add them
plan.total_tokens += items[i].tokens; //add to total plan
}
std::size_t recent_start = 0; //count tokens
if(keep_recent < items.size()){
    recent_start = items.size() - keep_recent;
}
    for(std::size_t i = 0; i < items.size(); i++) { //go through whole items vector
        if(items[i].role == Role::System || items[i].pinned || i >= recent_start){ //check for system role, pinned message, and recent message
            continue; //prevent message from entering heap
        }
        heap.push({drop_rank(items[i].role), i}); 
}
    while(plan.total_tokens > budget && heap.size() > 0){
    std::size_t index = heap.pop().second;
    keep[index] = false; //mark message = false    
    plan.total_tokens -= items[index].tokens; //access # of tokens to subtract
    }
    for(std::size_t i = 0; i < items.size(); i++) { //go through whole items vector
        if(keep[i] == true){
            plan.keep.push_back(i); //add i to keep if keep[i] is true
        }
}
    plan.over_budget = plan.total_tokens > budget; //set if plan is over budget if the total tokens > budget
    return plan; //return the plan
}

