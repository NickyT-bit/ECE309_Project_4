# Final Project Design Log
**Author:** <Nickolai Tomczak> · **P2 code used:** <instructor reference> · **P3 code used:** <instructor reference>
**Tools used:** <ChatGPT for data structure clarifications, implementation guidance, code debugging, performance test assistance>


## 1. LRU cache: why get and put are O(1)
The LRU cache uses an unordered map along with a doubly linked list. THe unordered map allows nodes to be found without having to search the whole list. The head of the list is the most recently used node, while the tail is the least recently used node.
When get() finds a node somewhere in the middle, the previous' next node pointer and the next's previous node pointer connect to the others node. The selected node's previous and next are then set to nullptr. To move the node that has been selected to the front, the previous pointer stays null, while the next pointer is set to the current head. Then, the current head's previous pointer is set to the selected node. Lastly, the head is updated to point to the select node.
When put() evicts, the previous node of the tail becomes the new tail, and next pointer is set to nullptr. If there's only one node, both the head and the tail become null. The removed node's pointers are cleared, its key is erased, and the node is deleted. After that, the new node is added and placed at the head with the same pointer changes. If the list is empty, the tail is updated as well to the new node.
Both are O(1) usually because the unordered map gives average constant-time access, and the number of pointer changes don't depend on size of the cache.

## 2. Heap and top_k
The min-heap uses a vector to store elements. When an element is added, sift-up is used to keep the heap property, while sift-down is used to remove the smallest element.
The top_k() function only needs to uphold a heap of at most k elements. After that, incoming elements are only compared to the smallest element and replaces it if larger. Since heap insertion and removal take O(logk) time, processing n elements takes O(n log k) instead of the O(n logn) required by a full sort.
Using 100,000 randomly generated integers and k = 10 in one of the tests I added, these are the obtained results:
Method:             Time(ms)
Heap top_k          7.67856
Full sort           136.705
Both methods got the same results, however top_k was way faster.
## 3. BST height
The memory index uses a binary search tree(BST) where smaller IDs are placed on the left and larger IDs are placed on the right. I tested the height of two trees containing the same 1,000 IDs, with one inserted in sequence while the other is inserted in a shuffled order.
Insertion Order               Height
Sequential                    1,000
Shuffled                      22
When IDs are put in sequentially, every new node is the right child of the previous node. This makes the tree behave similarly to a linked list. Due to this, find() may go through every node, resulting in O(n) time complexity.
Shuffling the IDs reduces the height many times over, but it doesn't guarantee a balanced tree. using an AVL tree would fix this issue by making the search's time complexity O(log n).

## 4. Three colors in DFS
Three colors are used in depth-first search to figure the current color/state of each node. White is an unvisited node, gray is a currently-being-processed node, and black is completely processed.
If every previously visited node were treated as a cycle, the program would report incorrectly that there is a cycle even though there isn't one. By distinguishing gray from black nodes, the program can find actual cycles while letting multiple skills share the same dependency.

## 5. Inverted index vs. linear scan
The inverted index uses an unordered map to associate words with IDs of documents with said words. This lets the search function look at the relevant posting lists instead of going through every document.
For the performance test, I generated three different amounts of documents, with 10% of hte documents containing the search terms. Each search method was done 100 times, and the average time was found.

| documents | index (ms/query) | linear (ms/query) |
|---|---|---|
| 100 |0.0644728 |0.710267 |
| 1,000 |0.158879 |7.11912 |
| 5,000 |0.715631 |36.1534 |

with the results obtained from my test, indexed searching becomes more and more beneficial as the numbe of documents increase. at 5000 documents, the indexed search was over 50 times faster. Both methods gave the same results.

## 6. Threat model
The default policy chian protects against unauthorized programs, patterns that are forbidden, excessive command requests in a short amount of time, and some commands being executed without confirmation. Even with this, programs such as python 3 are on the allowlist and could possibly execute dangerous code. The policy chain cannot detect every harmful action just by checking names and patterns, meaning it should not be seen as a complete security sandbox.

## 7. What I would design differently
If I did this project again, I would definitely start a bit earlier so I could have more time to implement more tests and implement them while creating each data stracture instead of all at the end. Although the eight given tests and my three other performance tests were good, I did not complete the full twenty-test requirement.