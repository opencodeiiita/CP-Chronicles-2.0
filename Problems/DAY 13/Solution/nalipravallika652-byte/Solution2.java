import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

public class Solution2 {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        
        int n = Integer.parseInt(st.nextToken());
        int x = Integer.parseInt(st.nextToken());
        
        int[] w = new int[n];
        st = new StringTokenizer(br.readLine());
        for (int i = 0; i < n; i++) {
            w[i] = Integer.parseInt(st.nextToken());
        }
        
        int totalMasks = 1 << n;
        int[] rides = new int[totalMasks];
        int[] lastWeight = new int[totalMasks];
        
        rides[0] = 1;
        lastWeight[0] = 0;
        
        for (int mask = 1; mask < totalMasks; mask++) {
            rides[mask] = n + 1;
            lastWeight[mask] = x + 1;
            
            for (int i = 0; i < n; i++) {
                if ((mask & (1 << i)) != 0) {
                    int prev = mask ^ (1 << i);
                    int candRides = rides[prev];
                    int candWeight = lastWeight[prev];
                    
                    if (candWeight + w[i] <= x) {
                        candWeight += w[i];
                    } else {
                        candRides++;
                        candWeight = w[i];
                    }
                    
                    if (candRides < rides[mask] || 
                        (candRides == rides[mask] && candWeight < lastWeight[mask])) {
                        rides[mask] = candRides;
                        lastWeight[mask] = candWeight;
                    }
                }
            }
        }
        
        System.out.println(rides[totalMasks - 1]);
    }
}
