#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Structure for Binary Tree Node
typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// Structure for Queue (for level order construction)
typedef struct QueueNode {
    TreeNode* treeNode;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
} Queue;

// Queue operations
Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

bool isQueueEmpty(Queue* q) {
    return q->front == NULL;
}

void enqueue(Queue* q, TreeNode* node) {
    QueueNode* temp = (QueueNode*)malloc(sizeof(QueueNode));
    temp->treeNode = node;
    temp->next = NULL;
    
    if (q->rear == NULL) {
        q->front = q->rear = temp;
        return;
    }
    
    q->rear->next = temp;
    q->rear = temp;
}

TreeNode* dequeue(Queue* q) {
    if (isQueueEmpty(q)) return NULL;
    
    QueueNode* temp = q->front;
    TreeNode* node = temp->treeNode;
    q->front = q->front->next;
    
    if (q->front == NULL) q->rear = NULL;
    
    free(temp);
    return node;
}

// Create a new tree node
TreeNode* createNode(int val) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Build tree from level order traversal
TreeNode* buildTree(int* levelOrder, int n) {
    if (n == 0 || levelOrder[0] == 0) return NULL;
    
    TreeNode* root = createNode(1);
    Queue* q = createQueue();
    enqueue(q, root);
    
    int i = 1;
    while (i < n && !isQueueEmpty(q)) {
        TreeNode* curr = dequeue(q);
        
        // Left child
        if (i < n) {
            if (levelOrder[i] == 1) {
                curr->left = createNode(1);
                enqueue(q, curr->left);
            }
            i++;
        }
        
        // Right child
        if (i < n) {
            if (levelOrder[i] == 1) {
                curr->right = createNode(1);
                enqueue(q, curr->right);
            }
            i++;
        }
    }
    
    free(q);
    return root;
}

// Subtask 1: Find minimum number of phones
// Returns: 0 = node doesn't need phone, 1 = node has phone, 2 = node is covered
int minPhonesHelper(TreeNode* node, int* phoneCount) {
    if (node == NULL) return 2; // NULL nodes are considered covered
    
    int left = minPhonesHelper(node->left, phoneCount);
    int right = minPhonesHelper(node->right, phoneCount);
    
    // If any child is not covered, current node must have a phone
    if (left == 0 || right == 0) {
        (*phoneCount)++;
        return 1;
    }
    
    // If any child has a phone, current node is covered
    if (left == 1 || right == 1) {
        return 2;
    }
    
    // Both children are covered but don't have phones, current node needs coverage
    return 0;
}

int minPhones(TreeNode* root) {
    int phoneCount = 0;
    int state = minPhonesHelper(root, &phoneCount);
    
    // If root is not covered, it needs a phone
    if (state == 0) phoneCount++;
    
    return phoneCount;
}

// Generate first n prime numbers
void generatePrimes(int n, int* primes) {
    int count = 0;
    int num = 2;
    
    while (count < n) {
        bool isPrime = true;
        
        if (num < 2) {
            isPrime = false;
        } else {
            for (int i = 2; i * i <= num; i++) {
                if (num % i == 0) {
                    isPrime = false;
                    break;
                }
            }
        }
        
        if (isPrime) {
            primes[count++] = num;
        }
        num++;
    }
}

// Subtask 2: Count pairs with XOR outside range [l, r]
int countPairsOutsideRange(int m, int l, int r) {
    int* primes = (int*)malloc(m * sizeof(int));
    generatePrimes(m, primes);
    
    int count = 0;
    
    // Check all pairs
    for (int i = 0; i < m; i++) {
        for (int j = i + 1; j < m; j++) {
            int xorValue = primes[i] ^ primes[j];
            
            // If XOR is outside [l, r], increment count
            if (xorValue < l || xorValue > r) {
                count++;
            }
        }
    }
    
    free(primes);
    return count;
}

// Free the tree
void freeTree(TreeNode* root) {
    if (root == NULL) return;
    
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    int n;
    scanf("%d", &n);
    
    int* levelOrder = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        scanf("%d", &levelOrder[i]);
    }
    
    // Build the tree
    TreeNode* root = buildTree(levelOrder, n);
    
    // Subtask 1: Find minimum phones
    int m = minPhones(root);
    printf("%d\n", m);
    fflush(stdout);
    
    // Check if we need to do subtask 2
    int l, r;
    if (scanf("%d", &l) == 1 && scanf("%d", &r) == 1) {
        // Subtask 2: Count pairs outside range
        int pairsOutside = countPairsOutsideRange(m, l, r);
        printf("%d\n", pairsOutside);
        fflush(stdout);
    }
    
    // Cleanup
    free(levelOrder);
    freeTree(root);
    
    return 0;
}