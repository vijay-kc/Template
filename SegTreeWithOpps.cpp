#include <bits/stdc++.h>
using namespace std;

class SegTree
{
public:
    vector<int> seg;
    SegTree(int n)
    {
        seg.resize((n*4)+1);
    }
    // build function for range min
    void build(int ind,int low,int high,vector<int>&arr){
        // for single element 
        if(low==high){
            seg[ind]=arr[low];
            return ;
        }
        int mid=(low+high)/2;
        build((2*ind)+1,low,mid,arr);
        build((2*ind)+2,mid+1,high,arr);
        seg[ind]= min(seg[(2*ind)+1],seg[(2*ind)+2]);
    }
    // query function for range min
    int query(int ind, int low,int high,int start,int end){
        // no overlap
        if(high<start || end<low){
            return INT_MAX;
        }
        // complete overlap
        if(low>=start && high<=end){
            return seg[ind];
        }
        // partial overlap
        int mid=(low+high)/2;
        int left=query((2*ind)+1,low,mid,start,end);
        int right=query((2*ind)+2,mid+1,high,start,end);
        return min(left,right);
    }

    // point update
    void update(int ind,int low,int high,int i,int val){
        // for single element
        if(low==high){
            seg[ind]=val;
            return;
        }
        int mid=(low+high)/2;
        if(i<=mid) update((2*ind)+1,low,mid,i,val);
        else update((2*ind)+2,mid+1,high,i,val);
        seg[ind]=min(seg[(2*ind)+1],seg[(2*ind)+2]);
    }



};

int main()
{   int n;
    cin>>n;
    vector<int>arr(n);
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    SegTree sg(n);
    sg.build(0,0,n-1,arr);
    int q;
	cin >> q;
	while (q--) {
		int type;
		cin >> type;
		if (type == 1) {
			int l, r;
			cin >> l >> r;
			cout << sg.query(0, 0, n - 1, l, r) << endl;
		}
		else {
			int i, val;
			cin >> i >> val;
			sg.update(0, 0, n - 1, i, val);
			arr[i] = val;
		}
	}
    
    return 0;
}