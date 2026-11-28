class Solution {
public:
    bool isValid(string s) {
        //instead of writting if-else for brackets if('[' || '{' || '(' ) use unorder_map
        unordered_map<char,int> symbols = {{'(',-1}, {'{',-2}, {'[',-3},{')',1}, {'}',2}, {']',3} };
        
        stack<char> st;

        for(auto ch: s){        //checking open brackets and push it to the stack.
            if(symbols[ch] < 0){
                st.push(ch);
            }

            else{                               //if close bracket 
                if(st.empty()) return false;    //check stack is empty or not
                char top = st.top();            //check the corresponding bracet is same or not.
                if(symbols[top] + symbols[ch] != 0){ // if not, eg: '{' for this ')'
                    return false;        //if brackets are not corresponding then return false             
                }
                st.pop();       //otherwise, pop() the top element and continue.
            }
        }

        if(st.empty()) return true;    //in the end, if all found all corresponding brackets and stack is empty now, then return true.
        return false;           //if the stack is not emtpy and still contains some open brackets, then it's not a balance case then return false.
        
    }
};