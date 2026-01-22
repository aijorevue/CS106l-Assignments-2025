#include "spellcheck.h"
#include <algorithm>
#include <vector>
#include <iterator>
#include <cctype>
#include <ranges> 

template <typename Iterator, typename UnaryPred>
std::vector<Iterator> find_all(Iterator begin, Iterator end, UnaryPred pred){
  std::vector<Iterator> result;
    result.push_back(begin);
    for (auto it = begin; it != end; ++it) {
        if (pred(*it)) result.push_back(it);
    }
    result.push_back(end);
    return result;
}
Corpus tokenize(std::string& source) {
  /* TODO: Implement this method */
  
  auto iters=find_all(source.begin(),source.end(),[](unsigned char ch){return std::isspace(ch);});
  
  std::set<Token>tokens;

  std::transform(
    iters.begin(),iters.end()-1,iters.begin()+1,std::inserter(tokens,tokens.end()),[&source](auto it1,auto it2){
      return Token(source,it1,it2);
    }
  );
  std::erase_if(tokens,[](const Token& t){
    return t.content.empty();
  });
  return tokens;
}

namespace rv=std::ranges::views;
std::set<Misspelling> spellcheck(const Corpus& source, const Dictionary& dictionary) {
  /* TODO: Implement this method */
  auto view=source|rv::filter([&dictionary](const Token& t){
    return !dictionary.contains(t.content);
  })
    | rv::transform([&dictionary](const Token &t){
      auto suggestions_view=dictionary|rv::filter([&t](const std::string &word){
        return levenshtein(t.content,word)==1;
      });

      std::set<std::string> suggestions(suggestions_view.begin(), suggestions_view.end());
    
      return Misspelling { t, suggestions };
    })

  | rv::filter([](const Misspelling &m){
    return !m.suggestions.empty();
  });
  return std::set<Misspelling>(view.begin(),view.end());
};

/* Helper methods */

