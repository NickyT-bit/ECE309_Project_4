// src/skills/skill_index.cpp — YOU IMPLEMENT. Spec §6.3.

#include "skills/skill_index.h"
#include "util/min_heap.h"
#include "util/text.h"

void SkillIndex::add(std::size_t doc_id, std::string_view text) {
for(const std::string& word : unique_tokens(text)){ //for loop checking all tokens & making sure no repeat words
    postings_[word].push_back(doc_id); //creates vector if it doesnt exist, and appends doc_id to vector
    }
}

const std::vector<std::size_t>* SkillIndex::postings(std::string_view word) const {
auto it = postings_.find(std::string(word)); //search map for word
if(it == postings_.end()){ //checks if word DNE
    return nullptr; //return nullptr if document doesn't contain word
}
else{
    return &it->second; //return pointer to list of document IDs if word does exist
}
}

std::size_t SkillIndex::word_count() const noexcept {
    return postings_.size(); //just return size of postings_
}

std::vector<std::size_t> SkillIndex::search(std::string_view query, std::size_t k) const {
    if(k==0){
        return {};
    }
    std::unordered_map<std::size_t, std::size_t> score;
    for(const std::string& word : unique_tokens(query)){ //go through all ids
        auto ids = postings(word);
        if(ids == nullptr){ //skip through nullptr ids
            continue;
        }
        else{
            for(const std::size_t doc_id : *ids){ //loop through document IDs
            score[doc_id]++; //increases document score
            }
        }
    }
    std::vector<std::pair<std::size_t, std::size_t>> ranked; //turns scores into score and id pairs
    for(const auto& entry : score){
        ranked.push_back({entry.second, entry.first});
    }
    auto bottom = [](const auto& a, const auto& b){ //lambda to tie break and see whos worse if scores tied
    if(a.first != b.first){
        return a.first < b.first;
        }
    else{
        return a.second > b.second;
        }
    };
    auto best = top_k(ranked, k, bottom); //use lambda
    std::vector<std::size_t> result; //result vector
    for(const auto& entry : best){ //go thru best and append to result
        result.push_back(entry.second);
    }
    return result;
}