class Solution {
public:
    int findComplement(int num) {
        int mask = 0, temp = num;

        // Build a mask with all bits set to 1, same length as num
        while (temp) {
            mask = (mask << 1) | 1;
            temp >>= 1;
        }

        return num ^ mask;  // XOR to flip bits
    }
};
