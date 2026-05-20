#include "slug.hpp"

#include <stdexcept>
#include <algorithm>
#include <limits>

namespace cppshort
{

    std::string SlugCodec::Encode(std::uint64_t value)
    {
        if (value == 0)
        {
            return "0";
        }
        std::string answer = "";
        while (value > 0)
        {
            int reminder=value%kBase;
            value=value/kBase;
            answer+=kAlphabet[reminder];
        }
        std::reverse(answer.begin(),answer.end());
        return answer;
    }

    std::uint64_t SlugCodec::Decode(std::string_view slug)
    {
        if (slug.empty()){
            throw std::invalid_argument("empty_slug");
        }
        std::uint64_t result=0;
        for (auto c:slug){
            int digit_value;
            if (c>='0' && c<='9'){
                digit_value=c-'0';
            }else if(c>='a' && c<='z'){
                digit_value=c-'a'+10;
            }else if(c>='A' && c<='Z'){
                digit_value=c-'A'+36;
            }else{
                throw std::invalid_argument("invalid character");
            }
            if (result > std::numeric_limits<unsigned long>::max() / 62) 
                throw std::invalid_argument("overflow");
            result=result*62+digit_value;
        }
        return result; 
    }

} // namespace cppshort
