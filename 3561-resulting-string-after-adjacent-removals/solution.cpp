class Solution {
public:
    string resultingString(string s) {
        int n=s.length();
        string ans="";
        stack<char>st;
        for(char ch:s){
            if(!st.empty()){
                char c = st.top();              
               if (abs(c - ch) == 1 || abs(c - ch) == 25) {
                    st.pop();
                    continue;
                }
            }
            st.push(ch);
        }
        while (!st.empty()) {
            ans += st.top();
            st.pop();
        }
        reverse(ans.begin(),ans.end());
        return ans;
    }
};