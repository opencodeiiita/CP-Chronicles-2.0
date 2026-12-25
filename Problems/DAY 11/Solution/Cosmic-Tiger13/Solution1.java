/*
Time Complexity: O(n + m)
Space Complexity: O(n + m).

Each requirement (a, b) adds a directed edge a -> b and increments the in-degree of b. Using Kahn's algorithm, we push all courses with in-degree 0 into a queue
because they have no prerequisites left. Repeatedly popping a course u, appending it to our order, and decrementing the in-degree of each neighbor v unlocks new
courses as soon as their prerequisites finish. If the final order contains fewer than n courses, the graph has a cycle and no valid schedule exists,
so we print IMPOSSIBLE.
*/

import java.util.*;

public class Main
{
    public static void main(String args[])
    {
        Scanner sc=new Scanner(System.in);
        int n=sc.nextInt();
        int m=sc.nextInt();

        // Build adjacency list and track remaining prerequisites per course
        ArrayList<Integer> adj[]=new ArrayList[n+1];
        int indegree[]=new int[n+1];
        for(int i=1;i<=n;i++)
        {
            adj[i]=new ArrayList<>();
        }

        for(int i=0;i<m;i++)
        {
            int a=sc.nextInt();
            int b=sc.nextInt();
            adj[a].add(b);
            indegree[b]++;
        }

        // Queue holds all courses that currently have 0 prerequisites
        ArrayDeque<Integer> q=new ArrayDeque<>();
        for(int i=1;i<=n;i++)
        {
            if(indegree[i]==0)
            {
                q.add(i);
            }
        }

        int order[]=new int[n];
        int idx=0;

        // Kahn's algorithm for topological sort
        while(!q.isEmpty())
        {
            int u=q.poll();
            order[idx++]=u;

            for(int v:adj[u])
            {
                indegree[v]--;
                if(indegree[v]==0)
                {
                    q.add(v);
                }
            }
        }

        // Fewer than n courses means a cycle exists
        if(idx<n)
        {
            System.out.println("IMPOSSIBLE");
        }
        else
        {
            StringBuilder sb=new StringBuilder();
            for(int i=0;i<n;i++)
            {
                sb.append(order[i]).append(" ");
            }
            System.out.println(sb.toString().trim());
        }
    }
}
