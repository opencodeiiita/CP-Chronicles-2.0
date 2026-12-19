/*
Time complexity :O(1)
Space complexity :O(1)

Its a geometric progression type probability question where we want an indivisual to win 
Hence the equation becomes p + p'q'p + p'q'p'q'p .... inf 
*/

import java.util.*;
import java.lang.*;
import java.io.*;
 
public class Codechef
{
	public static void main (String[] args) throws java.lang.Exception
	{
		Scanner sc=new Scanner(System.in);
		
		int a=sc.nextInt();
		int b=sc.nextInt();
		int c=sc.nextInt();
		int d=sc.nextInt();
		
		double sum =  ((a*d)/((a*d+b*c-a*c)*1.0));
		
		System.out.println(sum);
 
	}
}
