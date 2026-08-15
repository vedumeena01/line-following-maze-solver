"""
Maze Solver Algorithm Simulator (Left-Hand Rule & Shortest Path Optimization)
Author: Vedprakash Meena
"""

class MazeSolver:
    def __init__(self):
        self.raw_path = []
        self.optimized_path = []

    def solve_pass(self, recorded_turns):
        print(f"[*] Initial Exploration Path: {' -> '.join(recorded_turns)}")
        self.raw_path = recorded_turns.copy()
        self.optimize()

    def optimize(self):
        path = self.raw_path.copy()
        i = 0
        while i < len(path) - 2:
            if path[i+1] == 'B':  # Dead end encountered
                sub = "".join(path[i:i+3])
                replacement = self._replace_turn(sub)
                if replacement:
                    path[i:i+3] = [replacement]
                    i = 0  # Re-evaluate
                    continue
            i += 1
        self.optimized_path = path
        print(f"[+] Globally Optimized Shortest Path: {' -> '.join(self.optimized_path)}")

    def _replace_turn(self, sub):
        table = {
            "LBR": "B",
            "LBS": "R",
            "RBL": "B",
            "SBL": "R",
            "SBS": "B",
            "LBL": "S"
        }
        return table.get(sub, None)

if __name__ == "__main__":
    solver = MazeSolver()
    # Sample maze run with dead ends
    test_run = ['L', 'B', 'L', 'S', 'L', 'B', 'R', 'S']
    print("=" * 50)
    print("Autonomous Maze-Solving Simulation Demo")
    print("=" * 50)
    solver.solve_pass(test_run)
