
import java.util.*;

class Node {
    int[] keys;
    Node[] children;
    int n;
    boolean leaf;

    Node(int order, boolean leaf) {
        keys = new int[order];
        children = new Node[order + 1];
        n = 0;
        this.leaf = leaf;
    }
}

class Split {
    int key;
    Node right;

    Split(int key, Node right) {
        this.key = key;
        this.right = right;
    }
}

class BTree {
    int order;
    Node root;

    BTree(int order) {
        this.order = order;
        root = new Node(order, true);
    }

    boolean search(Node node, int key) {
        int i = 0;

        while (i < node.n && key > node.keys[i])
            i++;

        if (i < node.n && node.keys[i] == key)
            return true;

        if (node.leaf)
            return false;

        return search(node.children[i], key);
    }

    void insert(int key) {
        if (search(root, key)) {
            System.out.println(
                "Duplicate key; tree unchanged."
            );
            return;
        }

        Split result = insertRecursive(root, key);

        if (result != null) {
            Node newRoot = new Node(order, false);

            newRoot.keys[0] = result.key;
            newRoot.children[0] = root;
            newRoot.children[1] = result.right;
            newRoot.n = 1;

            root = newRoot;
        }
    }

    Split insertRecursive(Node node, int key) {
        int i = 0;

        if (node.leaf) {
            while (i < node.n && node.keys[i] < key)
                i++;

            for (int j = node.n; j > i; j--)
                node.keys[j] = node.keys[j - 1];

            node.keys[i] = key;
            node.n++;

        } else {
            while (i < node.n && key > node.keys[i])
                i++;

            Split result = insertRecursive(
                node.children[i], key
            );

            if (result == null)
                return null;

            for (int j = node.n; j > i; j--)
                node.keys[j] = node.keys[j - 1];

            for (int j = node.n + 1; j > i + 1; j--)
                node.children[j] = node.children[j - 1];

            node.keys[i] = result.key;
            node.children[i + 1] = result.right;
            node.n++;
        }

        if (node.n < order)
            return null;

        // Split overflowing node
        int mid = node.n / 2;
        int median = node.keys[mid];

        Node right = new Node(order, node.leaf);

        right.n = node.n - mid - 1;

        for (int j = 0; j < right.n; j++)
            right.keys[j] = node.keys[mid + 1 + j];

        if (!node.leaf) {
            for (int j = 0; j <= right.n; j++)
                right.children[j] =
                    node.children[mid + 1 + j];
        }

        node.n = mid;

        return new Split(median, right);
    }

    void inorder(Node node) {
        int i;

        for (i = 0; i < node.n; i++) {
            if (!node.leaf)
                inorder(node.children[i]);

            System.out.print(node.keys[i] + " ");
        }

        if (!node.leaf)
            inorder(node.children[i]);
    }

    void display() {
        Queue<Node> queue = new LinkedList<>();
        Queue<Integer> levels = new LinkedList<>();

        queue.add(root);
        levels.add(0);

        int currentLevel = -1;

        while (!queue.isEmpty()) {
            Node node = queue.poll();
            int level = levels.poll();

            if (level != currentLevel) {
                currentLevel = level;
                System.out.print("\nLevel " + level + ": ");
            }

            System.out.print("[");

            for (int i = 0; i < node.n; i++) {
                System.out.print(node.keys[i]);

                if (i < node.n - 1)
                    System.out.print(" | ");
            }

            System.out.print("]  ");

            if (!node.leaf) {
                for (int i = 0; i <= node.n; i++) {
                    queue.add(node.children[i]);
                    levels.add(level + 1);
                }
            }
        }

        System.out.println();
    }
}

public class BTreeImplementation {

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        System.out.print("Enter number of keys: ");
        int n = sc.nextInt();

        int[] values = new int[n];

        System.out.print("Enter keys: ");
        for (int i = 0; i < n; i++)
            values[i] = sc.nextInt();

        System.out.print(
            "Enter B-Tree order (minimum 3): "
        );

        int order = sc.nextInt();

        if (order < 3) {
            System.out.println("Invalid order.");
            sc.close();
            return;
        }

        BTree tree = new BTree(order);

        System.out.println("\nInitial tree:");
        tree.display();

        for (int i = 0; i < n; i++) {
            System.out.println(
                "\nStep " + (i + 1) +
                ": Insert " + values[i]
            );

            tree.insert(values[i]);

            tree.display();

            System.out.print("In-order: ");
            tree.inorder(tree.root);
            System.out.println();
        }

        System.out.println("\nFinal tree:");
        tree.display();

        System.out.print("\nFinal in-order: ");
        tree.inorder(tree.root);

        sc.close();
    }
}
