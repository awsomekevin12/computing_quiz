class Stack(list):
    def push(self, item):
        self.append(item)

    def pop(self):
        if not self:
            raise IndexError("pop from empty Stack")
        # call list.pop() using super()
        return super().pop()

    def peek(self):
        return self[-1] if self else None

    def is_empty(self):
        return len(self) == 0
