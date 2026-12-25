/*
Time Complexity: O(n)
Space Complexity: O(n)

Removing all leaves simultaneously for k operations is multi-source BFS (peeling) by layers. Every vertex with initial degree <= 1 is removed on operation 1;
decrementing its neighbors' degrees as it peels reveals the leaves for operation 2, and so on. Using a queue, we assign each vertex its removal step layer[u] 
(where initial leaves have layer = 1, and a neighbor gets layer[u] + 1 as soon as its remaining degree drops to 1). After the BFS, every vertex with layer[u] <= k 
is gone, so the remaining count is n - removed, which also naturally handles the n = 1 and n = 2 cases.

*/

import java.util.*;
import java.io.*;

public class Main
{
    static class FastScanner
    {
        private final byte[] buffer=new byte[1<<16];
        private int ptr=0,len=0;
        private final InputStream in=System.in;

        private int readByte() throws IOException
        {
            if(ptr>=len)
            {
                len=in.read(buffer);
                ptr=0;
                if(len<=0)
                {
                    return -1;
                }
            }
            return buffer[ptr++];
        }

        int nextInt() throws IOException
        {
            int c=readByte();
            while(c<=' ')
            {
                if(c==-1)
                {
                    return -1;
                }
                c=readByte();
            }
            int sign=1;
            if(c=='-')
            {
                sign=-1;
                c=readByte();
            }
            int val=0;
            while(c>' ')
            {
                val=val*10+(c-'0');
                c=readByte();
            }
            return val*sign;
        }
    }

    public static void main(String args[]) throws Exception
    {
        FastScanner sc=new FastScanner();
        int t=sc.nextInt();
        StringBuilder out=new StringBuilder();

        while(t-->0)
        {
            int n=sc.nextInt();
            int k=sc.nextInt();

            int head[]=new int[n+1];
            Arrays.fill(head,-1);
            int to[]=new int[2*n];
            int next[]=new int[2*n];
            int deg[]=new int[n+1];
            int edgeIdx=0;

            for(int i=0;i<n-1;i++)
            {
                int u=sc.nextInt();
                int v=sc.nextInt();

                to[edgeIdx]=v;
                next[edgeIdx]=head[u];
                head[u]=edgeIdx++;
                deg[u]++;

                to[edgeIdx]=u;
                next[edgeIdx]=head[v];
                head[v]=edgeIdx++;
                deg[v]++;
            }

            int q[]=new int[n];
            int layer[]=new int[n+1];
            int qHead=0,qTail=0;

            // Initial leaves are removed on operation 1
            for(int i=1;i<=n;i++)
            {
                if(deg[i]<=1)
                {
                    layer[i]=1;
                    q[qTail++]=i;
                }
            }

            while(qHead<qTail)
            {
                int u=q[qHead++];
                int curLayer=layer[u];
                if(curLayer>=k)
                {
                    continue;
                }

                for(int e=head[u];e!=-1;e=next[e])
                {
                    int v=to[e];
                    deg[v]--;
                    if(deg[v]==1&&layer[v]==0)
                    {
                        layer[v]=curLayer+1;
                        q[qTail++]=v;
                    }
                }
            }

            int remaining=n-qTail;
            out.append(Math.max(0,remaining)).append('\n');
        }

        System.out.print(out.toString());
    }
}
