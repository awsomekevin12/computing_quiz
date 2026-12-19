class Queue(list):
    def enqueue(self, item):
        self.append(item)

    def dequeue(self):
        if self.is_empty():
            return None
        return self.pop(0)

    def is_empty(self):
        return len(self) == 0


