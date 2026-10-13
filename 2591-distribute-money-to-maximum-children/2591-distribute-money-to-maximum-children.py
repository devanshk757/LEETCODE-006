class Solution:
    def distMoney(self, money: int, children: int) -> int:
        # every child gets 1 dollar
        moneyLeft = money - children

        # if money cannot be distributed to all children
        if(moneyLeft < 0):
            return -1

        # if all children can get 8 dollars
        if(moneyLeft // 7 == children and moneyLeft % 7 == 0):
            return children

        # if a child can get 4 dollars
        if(moneyLeft // 7 == children - 1 and moneyLeft % 7 == 3):
            return children - 2
        
        # if not every child gets 8 dollars and nobody gets 4 dollars
        return min(children - 1, moneyLeft // 7)