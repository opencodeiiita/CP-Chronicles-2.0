/*
Time Complexity : O(n + q)
Space Complexity : O(n)

An apple starting at vertex u can fall from any leaf inside u's subtree, because every shake moves it to a child until it reaches a vertex with no children. 
Let leafCount[u] be the number of leaves in the subtree of u, computed once with a DFS from root 1. For a query (x, y), the two apples move independently,
so the first can fall from leafCount[x] leaves and the second from leafCount[y] leaves. By the multiplication principle, the total number of valid pairs (a, b) 
is leafCount[x] * leafCount[y]. Using long prevents overflow when multiplying large subtree leaf counts. Keep in mind that Scanner can be slow on large
Codeforces inputs, so BufferedReader is usually safer for submission.
*/



import java.util.*;
 
public class Main
{
    static ArrayList<Integer>[] adj;
    static long[] leafCount;
 
    static void dfs(int u, int parent)
    {
        boolean isLeaf = true; // Track whether u has any children in the rooted tree
 
        for (int v : adj[u])
        {
            if (v != parent)
            {
                isLeaf = false;
                dfs(v, u);
                leafCount[u] += leafCount[v]; // Accumulate reachable leaves from subtrees
            }
        }
 
        if (isLeaf)
        {
            leafCount[u] = 1; // A leaf can only fall from itself
        }
    }
 
    public static void main(String[] args)
    {
        Scanner sc = new Scanner(System.in);
        if (!sc.hasNextInt())
        {
            sc.close();
            return;
        }
 
        int t = sc.nextInt();
        StringBuilder out = new StringBuilder();
 
        while (t-- > 0)
        {
            int n = sc.nextInt();
            adj = new ArrayList[n + 1];
            leafCount = new long[n + 1];
 
            for (int i = 1; i <= n; i++)
            {
                adj[i] = new ArrayList<>();
            }
 
            for (int i = 0; i < n - 1; i++)
            {
                int u = sc.nextInt();
                int v = sc.nextInt();
                adj[u].add(v);
                adj[v].add(u);
            }
 
            dfs(1, 0); // Root the tree at vertex 1 and precompute subtree leaf counts
 
            int q = sc.nextInt();
            for (int i = 0; i < q; i++)
            {
                int x = sc.nextInt();
                int y = sc.nextInt();
 
                long ans = leafCount[x] * leafCount[y]; // Independent choices for both apples
                out.append(ans).append('\n');
            }
        }
 
        System.out.print(out.toString());
        sc.close();
    }
}
