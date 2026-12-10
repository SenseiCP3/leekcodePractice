#include <iostream>
#include <vector>
#include <bitset>
#include <map>
#include <unordered_map>
#include <algorithm>
#include <stack>
#include <queue>
#include <utility>
#include <set>

class MergeVectorsSolution {
public:
    static void merge(std::vector<int>& nums1, int m, std::vector<int>& nums2, int n) {
        int nums1Size = nums1.size();
        if ((m + n) != nums1Size || (m == 0 && n == 0))
            return;  // do nothing, bad premise.

        if (m == 0) {
            nums1 = nums2;
            return;
        }

        if (n == 0) {
            return;
        }

        int i = m + n - 1;
        int endMIdx = m - 1;
        int endNIdx = n - 1;

        while (i >=0) {
            if (endMIdx < 0) { // no more from M
                nums1[i] = nums2[endNIdx--];  // get it from N
            } else if (endNIdx < 0) { // no more from N
                nums1[i] = nums1[endMIdx--]; // get it from M
            } else { // get from either M or N depending which one is larger
                if (nums1[endMIdx] > nums2[endNIdx]) {
                    nums1[i] = nums1[endMIdx--];
                } else {
                    nums1[i] = nums2[endNIdx--];
                }            
            }
            i--;
        }
    }
};

class ReverseBitSolution {
public:
    int reverseBits(int n) {
        std::bitset<32> b;
        for (int i=31; i>=0; i--) {
            if ( (static_cast<unsigned int>(n) & (1 << i)) != 0)
                b.set(31 - i);
        }
        return static_cast<int>(static_cast<unsigned int>(b.to_ulong()));
    }
};

// O(n), O(1) space
class ClimbStairsSolution {
public:

    int waysToClimb(int steps, int stepsToTake) {
        if (steps == 0)
            return 1;
        if (steps == 1) {
            if (stepsToTake == 1)
                return 1;
            else
                return 0;
        }
        if (steps == 2)
            return 1;

        int newSteps = steps - stepsToTake;
        int pathA = waysToClimb(newSteps, 1);
        int pathB = waysToClimb(newSteps, 2);
        return pathA + pathB;
    }

    int waysToClimb2(int n) {
        if (n == 0)
            return 0; // no way
        if (n == 1)
            return 1; // only 1 way
        if (n == 2)
            return 2; // 2 ways

        // let's say we are now on step 3
        int stairNumber = 3; // we are at this stair
        int waysToReachPrevPrevStair = 1; // stair #1
        int waysToReachPrevStair = 2; // stair #2
        int waysToClimbCurrent = 0;

        while (stairNumber <= n) {
            waysToClimbCurrent = waysToReachPrevPrevStair + waysToReachPrevStair;

            // Shift the results forward for the next stair
            waysToReachPrevPrevStair = waysToReachPrevStair;
            waysToReachPrevStair = waysToClimbCurrent;

            stairNumber++; // Calculate next stair
        }

        return waysToClimbCurrent;
    }

    int climbStairs(int n) {
        if (n == 0)
            return 0;
        return waysToClimb2(n);

        /*
        if (n == 0)
            return 0;
        if (n == 1)
            return 1;

        int numWays = waysToClimb(n, 1) + waysToClimb(n, 2);
        return numWays;
        */
    }
};

class Solution {
public:
    int findMaxLength(std::vector<int>& nums) {
        // Stores: prefix sum -> first index where we saw that sum
        std::unordered_map<int, int> firstSeen;

        int sum = 0;        // Running prefix sum
        int maxLength = 0;  // Longest valid subarray found so far

        // Before the array starts, the prefix sum is 0 at index -1
        // This handles subarrays that start at index 0
        firstSeen[0] = -1;

        int numsSize = nums.size();
        // Iterate through every element in the array
        for (int i = 0; i < numsSize; i++) {

            // Convert 0 to -1 and 1 to +1
            // Equal number of 0s and 1s means the sum is 0
            sum += (nums[i] == 0) ? -1 : 1;

            // Check whether we have seen this prefix sum before
            if (firstSeen.find(sum) != firstSeen.end()) {

                // Same prefix sum means the subarray between
                // the previous index and current index has sum 0
                // Calculate its length and update the maximum
                maxLength = std::max(maxLength, i - firstSeen[sum]);

            } else {

                // First time seeing this prefix sum
                // Remember its index
                firstSeen[sum] = i;
            }
        }

        // Return the longest subarray with equal 0s and 1s
        return maxLength;        
    }
};

class TwoSumEqualTargetSolution {
public:
    // assumption: numbers are sorted
    std::vector<int> twoSum(std::vector<int>& numbers, int target) {
        int index1 = 0;
        int index2 = numbers.size() - 1;

        while (index2 > index1)
        {
            int sum = numbers[index1] + numbers[index2];
            if (sum == target) {
                return {index1 + 1, index2 + 1};
            } else if (sum < target) {
                index1++;
            } else if (sum > target) {
                index2--;
            }
        }
        return {}; // should never get here.
    }
};


class ThreeSumEqualsZeroSolution {
public:
    std::vector<std::vector<int>> threeSum(std::vector<int>& nums) {

        std::vector<std::vector<int>> results;

        // Sort the array so Two Pointers works
        std::sort(nums.begin(), nums.end());

        // Fix the first number
        int numsSize = nums.size();
        for (int i = 0; i < numsSize - 2; i++) {

            // Skip duplicate first numbers
            if (i > 0 && nums[i] == nums[i - 1])
                continue;

            // Two pointers for the remaining numbers
            int left = i + 1;
            int right = nums.size() - 1;

            while (left < right) {
                int sum = nums[i] + nums[left] + nums[right];
                if (sum == 0) { // Found a valid triplet
                    results.push_back( { nums[i], nums[left], nums[right]} );

                    // Move both pointers
                    left++;
                    right--;

                    // Skip duplicate left values
                    while (left < right && nums[left] == nums[left - 1]) {
                        left++;
                    }

                    // Skip duplicate right values
                    while (left < right && nums[right] == nums[right + 1]) {
                        right--;
                    }
                }
                else if (sum < 0) { // Sum is too small, increase it
                    left++;
                } else { // Sum is too large, decrease it
                    right--;
                }
            }
        }

        return results;
    }
};

/**
 * Definition for singly-linked list.
 */
 struct ListNode {
     int val;
     ListNode *next;
     ListNode(int x) : val(x), next(NULL) {}
 };

class DetectCycleSolution {
public:
    bool hasCycle(ListNode *head) {
        ListNode* slowPtr = head;
        ListNode* fastPtr = head;
        while (fastPtr != NULL && fastPtr->next != NULL) {
            if (fastPtr->next == slowPtr)
                return true;
            slowPtr = slowPtr->next;
            fastPtr = fastPtr->next->next;
        }
        return false;
    }
};

class DaysWaitToBeWarmerSolution {
public:
    std::vector<int> dailyTemperatures(std::vector<int>& temperatures) {
        int numDays = temperatures.size();
        std::vector<int> daysToGetWarm(numDays, 0);

        // store index of days
        std::stack<int> pendingDays;
        
        for (int curDayIdx=0; curDayIdx<numDays; curDayIdx++) {

            // if there are days we need to unwind to check
            while (!pendingDays.empty() &&
                temperatures[curDayIdx] > temperatures[pendingDays.top()])
            {
                // got a warmer day.
                int prevDayIdx = pendingDays.top();
                pendingDays.pop();

                daysToGetWarm[prevDayIdx] = curDayIdx - prevDayIdx;
            }
            // currentDay is colder
            pendingDays.push(curDayIdx);
        }
        return daysToGetWarm;
    }
};


/**
 * Definition for a binary tree node.
 */
  struct TreeNode {
     int val;
     TreeNode *left;
     TreeNode *right;
     TreeNode() : val(0), left(nullptr), right(nullptr) {}
     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 };

class MergeTree617Solution {
public:
    TreeNode* mergeTrees(TreeNode* root1, TreeNode* root2) {
        if (root1 == nullptr) return root2;
        if (root2 == nullptr) return root1;

        // each node holds a pair that we have to check
        // and decide how to merge.
        // Nodes to merge...
        std::queue<std::pair<TreeNode*, TreeNode*>> nodes;
        // initialize
        nodes.push({root1, root2});

        // will add nodes as needed.
        while (!nodes.empty()) {
            auto [n1, n2] = nodes.front();
            nodes.pop();
            n1->val += n2->val;

            // check both nodes' left
            if (n1->left == nullptr)
                n1->left = n2->left;
            else if (n2->left != nullptr)
                nodes.push({n1->left, n2->left});

            // check both nodes' right
            if (n1->right == nullptr)
                n1->right = n2->right;
            else if (n2->right != nullptr)
                nodes.push({n1->right, n2->right});
        }

        return root1; // values will be added to root1 branch
    }
};

class ValidateSodukuSolution {
public:

    bool hasSeenThisNumber(char ch, std::bitset<9>& b) {
        if (ch != '.') {
            int num = ch - '0';
            if (num < 1 || num > 9)
                return false;

            if (b.test(num - 1))
                return true;
            b.set(num - 1);
        }
        return false;
    }

    bool areAllValid3By3Boxes(std::vector <std::vector<char>>& board)
    {
        for (int row = 0; row < 9; row += 3) {
            for (int col = 0; col < 9; col += 3) {
                if (!isValid3By3Box(board, row, col, row + 3, col + 3))
                    return false;
            }
        }
        return true;
    }

    bool isValid3By3Box(
        std::vector<std::vector<char>>& tinyBoard,
        int xStart, int yStart,
        int xEnd, int yEnd)
    {
        std::bitset<9> b{ 0b000000000 };
        for (int i = xStart; i < xEnd; i++) {
            for (int j = yStart; j < yEnd; j++) {
                char ch = tinyBoard[i][j];
                if (hasSeenThisNumber(ch, b))
                    return false;
            }
        }
        return true;
    }

    bool isValidRow(std::vector<std::vector<char>>& board, const int rowNum) {
        std::bitset<9> b{ 0b000000000 };
        for (int col=0; col<9; col++)
        {
            char ch = board[rowNum][col];
            if (hasSeenThisNumber(ch, b))
                return false;
        }
        return true;
    }

    bool isValidCol(std::vector<std::vector<char>>& board, const int colNum) {
        std::bitset<9> b{ 0b000000000 };        
        for (int row=0; row<9; row++)
        {
            char ch = board[row][colNum];
            if (hasSeenThisNumber(ch, b))
                return false;
        }
        return true;
    }

    bool isValidSudoku(std::vector<std::vector<char>>& board) {
        for (int r = 0; r < 9; r++) {
            if (!isValidRow(board, r))
                return false;
        }
        for (int c = 0; c < 9; c++) {
            if (!isValidCol(board, c))
                return false;
        }
        return areAllValid3By3Boxes(board);
        /*
        return isValid3By3Box(board, 0, 0, 3, 3)
            && isValid3By3Box(board, 3, 0, 6, 3)
            && isValid3By3Box(board, 6, 0, 9, 3)
            && isValid3By3Box(board, 0, 3, 3, 6)
            && isValid3By3Box(board, 3, 3, 6, 6)
            && isValid3By3Box(board, 6, 3, 9, 6)
            && isValid3By3Box(board, 0, 6, 3, 9)
            && isValid3By3Box(board, 3, 6, 6, 9)
            && isValid3By3Box(board, 6, 6, 9, 9);
            */
    }
};

class FibSolution {
    public:
        static int solve(int n) {
            // 0, 1, 1, 2, 3, 5, ...
            if (n==0) return 0;
            // anything less than index 2, special case
            if (n<2)
                return 1;
            // let's start at index 2 ...
            int a = 0; // this is n-2
            int b = 1; // this is n-1
            // control loop needs to include index n
            for (int i=2; i<=n; i++)
            {
                int tmpA = a;
                a = b;        // new n-2
                b = tmpA + b; // new n-1
            }
            return b;
        }
};

struct BlahNode {
    int data;
    BlahNode* next;
};

class ReverseLinkedListSolution {
    public:

    static BlahNode* reverse(BlahNode* head) {
        if (head == nullptr)
            return head;

        BlahNode* previousNode = nullptr;
        BlahNode* currentNode = head;

        // "A->B->C->null"
        while (currentNode != nullptr) {
            // save the next ptr b/c currentNode is about to change
            BlahNode* nextNode = currentNode->next;

            currentNode->next = previousNode;

            // current becomes new previous
            previousNode = currentNode;

            // next becomes new current, looks ahead
            currentNode = nextNode;
        }
        return previousNode;
    }

    static BlahNode* initList(int n) {
        BlahNode* nextPtr = nullptr;
        BlahNode* node = nullptr;
        for (int i=10; i>0; i--)
        {
            node = new BlahNode{i, nextPtr};
            nextPtr = node;
        }
        return node;
    }

    static void dump(BlahNode* node) {
        std::cout << "List values [ ";
        while (node != nullptr) {
            BlahNode* nNode = node->next;
            std::cout << node->data << " ";
            node = nNode;
        }
        std::cout << "]" << std::endl;
    }

    static void cleanup(BlahNode* node) {
        // clean up
        while (node != nullptr) {
            BlahNode* nNode = node->next;
            delete node;
            node = nNode;
        }
    }
};


class RangedSumNumArraySolution {
public:
    RangedSumNumArraySolution(std::vector<int>& nums) {
        preCalc = nums;

        int numsSize = nums.size();
        if (numsSize < 2)
            return;

        for (int i=1; i<numsSize; i++) {
            preCalc[i] += preCalc[i-1];
        }
    }
    
    int sumRange(int left, int right) {
        if (left == 0) {
            return preCalc[right];
        }
        return preCalc[right] - preCalc[left - 1];
    }

    std::vector<int> preCalc;
};

class MaxNumberOfApplesSolutionLeetCode1196 {
public:
    static const int MAX_WEIGHT = 5000;
    static int maxNumberOfApples(std::vector<int>& weights) {

        int numApples = 0;
        int currentWeight = 0;
        std::sort(weights.begin(), weights.end());
        for (auto w: weights) {
            if (currentWeight + w <= MAX_WEIGHT) {
                currentWeight += w;
                numApples++;
            } else {
                break; // exceeded weight.
            }
        }
        return numApples;
    }
};


class HowManyItemsAreSmallerThanCurrentNumberSolution1365 {
    public:
    static std::vector<int> solve(std::vector<int>& nums) {
        std::vector<int> sortedNums = nums;
        std::sort(sortedNums.begin(), sortedNums.end());
        // [8, 1, 2, 2, 3] => [1, 2, 2, 3, 8]

        // bookkeep how many numbers are smaller than each number
        // key is number, value is how many numbers are smaller than it
        std::map<int, int> numSmallerThan;
        int sortedNumsSize = sortedNums.size();
        for (int i=0; i<sortedNumsSize; i++) {
            // the first time we see a number, the index is how many numbers are smaller than it.
            if (numSmallerThan.find(sortedNums[i]) == numSmallerThan.end()) {
                numSmallerThan[sortedNums[i]] = i;
            }
        }

        std::vector<int> answers;
        for (auto n: nums) {
            answers.push_back(numSmallerThan[n]);
        }
        return answers;
    };

};

// #### LeetCode1845SeatReservationManager
class SeatManager {
public:
    // min-heap... the value is the seat number.  smallest seat number at the top of the heap.
    // seat numbers are 1-indexed...
    std::priority_queue<int, std::vector<int>, std::greater<int>> availableSeats;

public:

    /*
      Initializes a manager with n seats.
      All seats are initially available.
    */
    SeatManager(int n) {
        for (int i=0; i<n; i++)
        {
            availableSeats.push(i + 1);
        }
    }

    /*
        - Finds the smallest-numbered available seat.
        - Reserves that seat.
        - Returns its seat number.
    */
    int reserve() {
        int seatNumber = availableSeats.top();
        availableSeats.pop();
        return seatNumber;
    }

    // - Makes the specified seat available again.
    void unreserve(int seatNumber) {
        availableSeats.push(seatNumber);
    }
};

namespace DesignTaskManagerLeet3408 {
    using Task = std::vector<int>;
    class TaskManager {
        public:
            // O(N log N)
            TaskManager(const std::vector<Task>& tasks) {
                for (auto t : tasks) {
                    add(t[0], t[1], t[2]);
                }
            }
            // O(log N)
            void add(int userId, int taskId, int priority) {
                taskMap[taskId] = {userId, priority};
                pq.push({priority, taskId});
            }
            // Updates the priority of an existing task.
            // O(log N)
            void edit(int taskId, int newPriority) {
                // save userId
                int userId = taskMap[taskId].first;
                // update taskMap's priority
                taskMap[taskId] = {userId, newPriority};
                pq.push({newPriority, taskId});
            }
            // O(1) average
            void rmv(int taskID) {
                taskMap.erase(taskID);
            }
            // returns its userId.
            int execTop() {
                while (!pq.empty()) {
                    auto [priority, taskId] = pq.top();
                    pq.pop();

                    // check if task still exists
                    if (taskMap.find(taskId) == taskMap.end()) {
                        continue; // no op, task no longer there
                    }
                    // check if task's current priority matches
                    // when enqueued
                    if (taskMap[taskId].second != priority) {
                        continue;  // whatever enqueued ain't same priority
                    }
                    int userId = taskMap[taskId].first;
                    taskMap.erase(taskId); // free the book keeping.
                    return userId;
                }
                return -1;
            }

        private:
            // stores current truth
            // taskId, <userId, priority>
            std::unordered_map<int, std::pair<int, int>> taskMap;
            // stores historical
            // max heap -- priority, taskId
            std::priority_queue<std::pair<int, int>> pq;
    };
};

namespace DesignEventManagerLeet3885 {
    // events[i] = [eventIdi, priority​​​​​​​i].
    class EventManager {
      public:
        EventManager(std::vector<std::pair<int, int>> events) {
            for (auto e : events) {
                eventIdToPriority_[e.first] = e.second;
                events_.insert({-(e.second), e.first});
            }
        }
      
        // Updates the priority of the active event with id eventId to newPriority
        void updatePriority(int eventId, int newPriority) {
            eventIdToPriority_[eventId] = newPriority;
        }
        // Removes and returns the eventId of the active event with the
        // highest priority. If multiple active events have the same
        // priority, return the smallest eventId among them.
        // If there are no active events, return -1.
        int pollHighest() {
            if (events_.empty())
                return -1;
            auto activeEvent = events_.begin();
            int eventId = activeEvent->second;
            events_.erase(*activeEvent);
            eventIdToPriority_.erase(eventId);
            return eventId;
        }

      private:
        // eventId to priority
        std::unordered_map<int, int> eventIdToPriority_;
        // sorted, smallest to greatest.
        // priority to eventId
        std::set<std::pair<int, int>> events_;
    };

};

int main() {


    std::vector<int> num1 = {1, 2, 7, 0, 0, 0};
    std::vector<int> num2 = {1, 3, 6};
    MergeVectorsSolution::merge(num1, 3, num2, 3);
    std::cout << "\n [ ";
    for (auto n : num1) {

        std::cout << n << " ";
    }
    std::cout << "]\n";

    std::cout << "#### Fib 0 [" << FibSolution::solve(0) << "]\n";
    std::cout << "#### Fib 1 [" << FibSolution::solve(1) << "]\n";
    std::cout << "#### Fib 2 [" << FibSolution::solve(2) << "]\n";
    std::cout << "#### Fib 3 [" << FibSolution::solve(3) << "]\n";
    std::cout << "#### Fib 4 [" << FibSolution::solve(4) << "]\n";
    std::cout << "#### Fib 5 [" << FibSolution::solve(5) << "]\n";
    std::cout << "#### Fib 6 [" << FibSolution::solve(6) << "]\n";
    std::cout << "#### Fib 7 [" << FibSolution::solve(7) << "]\n";

    // initialize LinkedList
    BlahNode* node = ReverseLinkedListSolution::initList(10);
    ReverseLinkedListSolution::dump(node);

    node = ReverseLinkedListSolution::reverse(node);
    ReverseLinkedListSolution::dump(node);

    ReverseLinkedListSolution::cleanup(node);

    std::vector<int> appleWeights1 = {100, 200, 150, 1000};
    std::vector<int> appleWeights2 = {3000, 2000, 150, 1000};
    std::cout << "#### MaxNumberOfApplesSolutionLeetCode1196 ["
              << MaxNumberOfApplesSolutionLeetCode1196::maxNumberOfApples(appleWeights1) << "]\n";
    std::cout << "#### MaxNumberOfApplesSolutionLeetCode1196 ["
              << MaxNumberOfApplesSolutionLeetCode1196::maxNumberOfApples(appleWeights2 ) << "]\n";


    std::cout << "#### HowManyItemsAreSmallerThanCurrentNumberSolution1365 \n";
    std::vector<int> nums = {8, 1, 2, 2, 3};
    std::cout << " given:  [8 1 2 2 3]\n";
    std::cout << " result: [";
    auto result = HowManyItemsAreSmallerThanCurrentNumberSolution1365::solve(nums);
    for (auto n : result) {
        std::cout << n << " ";
    }
    std::cout << "]\n";

    std::cout << "########## TaskMan" << std::endl;
    DesignTaskManagerLeet3408::TaskManager tm(
        {
            {1, 101, 10},
            {2, 102, 20},
            {3, 103, 15}
        }
    );
    tm.add(4, 104, 5);
    tm.edit(102, 8);
    std::cout << tm.execTop() << std::endl;
    tm.rmv(101);
    tm.add(5, 105, 15);
    std::cout << tm.execTop() << std::endl;

    std::cout << "############ Event Manager 1" << std::endl;
    {
        DesignEventManagerLeet3885::EventManager em(
            { {5, 7}, {2, 7}, {9, 4} }
        );
        std::cout << em.pollHighest() << std::endl;
        em.updatePriority(9, 7);
        std::cout << em.pollHighest() << std::endl;
        std::cout << em.pollHighest() << std::endl;
    }

    std::cout << "############ Event Manager 2" << std::endl;
    {
        DesignEventManagerLeet3885::EventManager em(
            { {4, 1}, {7, 2} }
        );
        std::cout << em.pollHighest() << std::endl;
        std::cout << em.pollHighest() << std::endl;
        std::cout << em.pollHighest() << std::endl;
    }

    return 0;
}