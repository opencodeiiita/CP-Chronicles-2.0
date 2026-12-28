class Solution {
    private int count = 0;

    public int countArrangement(int n) {
        boolean[] visited = new boolean[n + 1];
        backtrack(n, 1, visited);
        return count;
    }

    private void backtrack(int n, int pos, boolean[] visited) {
        // Base case: all positions from 1 to n are filled validly
        if (pos > n) {
            count++;
            return;
        }

        // Try placing each unused number at the current position `pos`
        for (int num = 1; num <= n; num++) {
            if (!visited[num] && (num % pos == 0 || pos % num == 0)) {
                visited[num] = true;              // Choose
                backtrack(n, pos + 1, visited);   // Explore
                visited[num] = false;             // Undo (Backtrack)
            }
        }
    }
}
