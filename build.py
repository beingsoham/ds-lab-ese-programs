import html, json, pathlib

ROOT = pathlib.Path(__file__).parent

PROBLEMS = [
    ("Stack: Reverse, Parenthesis, Palindrome", "Write a menu-driven program in C language to perform the following operations using stacks. 1. String Reverse. 2. Balancing Parenthesis 3. Palindrome checking of a String"),
    ("Infix to Postfix", "Write a menu-driven program for Expression conversion and evaluation using stack - Infix to Postfix Conversion"),
    ("Infix to Prefix", "Write a menu-driven program for Expression conversion and evaluation using stack - Infix to Prefix Conversion"),
    ("Simple / Linear Queue", "Write a C program that implements different types of queues and performs their primitive operations. The program should handle the following queue operations: a) Simple queue / Linear queue"),
    ("Circular Queue", "Write a C program that implements Circular Queue (Addq, Delq, Display) and performs their primitive operations."),
    ("Input Restricted Deque", "Write a C program that implements Double ended queue (Input restricted queue) and performs their primitive operations."),
    ("Output Restricted Deque", "Write a C program that implements Double ended queue (Output restricted queue) and performs their primitive operations."),
    ("Singly Linked List", "Write a C program to implement Singly Linked List"),
    ("Circular Linked List", "Write a C program to implement Circular Linked List"),
    ("Polynomial using Linked Lists", "Write a C program to perform operations on polynomials using different types of linked lists: a) Single Variable Polynomial (Singly and Doubly Linked List): Accept, display, and perform addition of two polynomials."),
    ("Generalized Linked List", "Write a C/C++ Program to perform operations on Generalized Linked Lists."),
    ("Binary Tree Operations", "Binary Tree Operations: Write a menu-driven program to create a Binary Tree and perform the following recursive operations on it. a) Preorder traversal b) Inorder Traversal c) Postorder Traversal d) Display mirror image of a tree without creating new tree e) Display height of a tree f) Display a tree level-wise g) Display the leaf nodes of a tree h) Equality of two trees."),
    ("BST: Recursive Operations", "Write a menu-driven program to create a Binary Search Tree and perform the following recursive operations on it. a) Preorder traversal b) Inorder Traversal c) Postorder Traversal d) Display mirror image of a tree without creating new tree e) Display height of a tree f) Display a tree level-wise g) Display the leaf nodes of a tree h) Equality of two trees."),
    ("BST: Insert, Search, Delete", "Write a menu-driven program to create a Binary Search Tree and perform the following operations on it. a) Insertion of an element b) Searching of an element c) Deletion of element"),
    ("Threaded Binary Tree", "Write a menu-driven program to implement the Threaded Binary Tree and perform the following operations on TBT: a. Creation of node b. Insertion of elements c. Searching d. Deletion of elements e. Print inorder traversal"),
    ("Graph: BFS", "Write a menu-driven C program to implement graph traversal techniques using Breadth First Search (BFS). The graph should be represented using an adjacency matrix. The program should allow users to create a graph and perform different traversal operations. The program must perform the following operations: 1. Create Graph 2. Display Graph 3. Perform BFS Traversal"),
    ("Graph: DFS", "Write a menu-driven C program to implement graph traversal techniques using Depth First Search (DFS). The graph should be represented using an adjacency matrix. The program should allow users to create a graph and perform different traversal operations. The program must perform the following operations: 1. Create Graph 2. Display Graph 3. Perform DFS Traversal"),
    ("Prim's Algorithm (MST)", "Implement Prim's algorithm to find the Minimum Spanning Tree (MST)"),
    ("Dijkstra's Algorithm", "Implement Dijkstra's algorithm to find the shortest path from a source vertex to all other vertices"),
]

nav, cards = [], []
for i, (title, stmt) in enumerate(PROBLEMS, 1):
    code = (ROOT / "src" / f"{i:02d}.c").read_text()
    nav.append(f'<a href="#p{i}"><span>{i:02d}</span>{html.escape(title)}</a>')
    cards.append(f'''
<section class="card" id="p{i}">
  <div class="head"><span class="num">{i:02d}</span><h2>{html.escape(title)}</h2></div>
  <p class="stmt">{html.escape(stmt)}</p>
  <div class="code">
    <div class="bar"><span>{i:02d}.c &middot; {code.count(chr(10))} lines</span><button class="copy">Copy code</button></div>
    <pre><code>{html.escape(code)}</code></pre>
  </div>
</section>''')

page = (ROOT / "template.html").read_text()
page = page.replace("{{NAV}}", "\n".join(nav)).replace("{{CARDS}}", "\n".join(cards))
(ROOT / "index.html").write_text(page)
print("wrote index.html")
