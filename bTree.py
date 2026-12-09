
class Node:
    def __init__(self):
        self.keys = []
        self.children = []

    @property
    def is_leaf(self):
        return not self.children


class BTree:
    def __init__(self, order):
        self.order = order
        self.root = Node()

    def search(self, node, key):
        i = 0

        while i < len(node.keys) and key > node.keys[i]:
            i += 1

        if i < len(node.keys) and node.keys[i] == key:
            return True

        if node.is_leaf:
            return False

        return self.search(node.children[i], key)

    def insert(self, key):
        if self.search(self.root, key):
            print("Duplicate key; tree unchanged.")
            return

        result = self._insert(self.root, key)

        if result:
            middle, left, right = result

            self.root = Node()
            self.root.keys = [middle]
            self.root.children = [left, right]

    def _insert(self, node, key):

        # Case 1: Insert into leaf node
        if node.is_leaf:
            pos = 0

            while pos < len(node.keys) and node.keys[pos] < key:
                pos += 1

            node.keys.insert(pos, key)

        # Case 2: Insert into internal node
        else:
            pos = 0

            while pos < len(node.keys) and key > node.keys[pos]:
                pos += 1

            result = self._insert(node.children[pos], key)

            if result:
                middle, left, right = result

                node.keys.insert(pos, middle)
                node.children[pos] = left
                node.children.insert(pos + 1, right)

        # Case 3: Split overflowing node
        if len(node.keys) >= self.order:

            mid = len(node.keys) // 2
            middle = node.keys[mid]

            left = Node()
            right = Node()

            left.keys = node.keys[:mid]
            right.keys = node.keys[mid + 1:]

            if not node.is_leaf:
                left.children = node.children[:mid + 1]
                right.children = node.children[mid + 1:]

            return middle, left, right

        return None

    def inorder(self):
        result = []

        def walk(node):
            for i, key in enumerate(node.keys):

                if not node.is_leaf:
                    walk(node.children[i])

                result.append(key)

            if not node.is_leaf:
                walk(node.children[-1])

        walk(self.root)
        return result

    def display(self):
        queue = [(self.root, 0)]
        current_level = -1

        while queue:
            node, level = queue.pop(0)

            if level != current_level:
                current_level = level
                print(f"\nLevel {level}: ", end="")

            print("[" + " | ".join(map(str, node.keys)) + "]", end="  ")

            for child in node.children:
                queue.append((child, level + 1))

        print()


def main():
    print("B-Tree insertion steps")

    values = list(map(int, input(
        "Enter keys (e.g. 10, 20, 5, 6): "
    ).replace(",", " ").split()))

    order = int(input(
        "Enter B-Tree order (minimum 3): "
    ))

    if order < 3:
        print("Enter an order of 3 or greater.")
        return

    tree = BTree(order)

    print("\nInitial tree:")
    tree.display()

    for step, key in enumerate(values, 1):

        print(f"\nStep {step}: Insert {key}")

        tree.insert(key)

        tree.display()

        print("In-order:", tree.inorder())

    print("\nFinal tree:")
    tree.display()

    print("Final in-order:", tree.inorder())


if __name__ == "__main__":
    main()
