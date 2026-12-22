#include <bits/stdc++.h>
#define nl '\n'
 
#ifdef DEBUG
#define LOG(x) cerr<<#x<<' '<<(x)<<nl;
#else
#define LOG(x)
#endif
 
using namespace std;
using ll = long long;
 
struct node{
    ll val = 0, sum = 0;
    int prior, sz=1;
    node *l = nullptr, *r = nullptr;
    node(ll val): val(val), sum(val), prior(rand()){};
};
 
const ll inf = 1ll << 62;
 
int sz(node* n){ return n ? n->sz : 0; }
ll getsum(node *n){ return n ? n->sum : 0; }
 
pair<node*, node*> split(node* n, ll val){
    if(!n) return {nullptr, nullptr};
    if(val <= n->val){
        auto [l, r] = split(n->l, val);
        n->l = r;
        n->sz = sz(n->l) + 1 + sz(n->r);
        n->sum = getsum(n->l) + n->val + getsum(n->r);
        return make_pair(l, n);
    }
    auto [l, r] = split(n->r, val);
    n->r = l;
    n->sz = sz(n->l) + 1 + sz(n->r);
    n->sum = getsum(n->l) + n->val + getsum(n->r);
    return make_pair(n, r);
}
 
pair<node*, node*> split_sum(node* n, ll sum){
    if(!n) return {nullptr, nullptr};
    //cerr<<n->sum<<' '<<sum<<nl;
    if(sum > getsum(n->r)){
        sum -= getsum(n->r) + n->val;
        auto [l, r] = split_sum(n->l, sum);
        n->l = r;
        n->sz = sz(n->l) + 1 + sz(n->r);
        n->sum = getsum(n->l) + n->val + getsum(n->r);
        return make_pair(l, n);
    }
    auto [l, r] = split_sum(n->r, sum);
    n->r = l;
    n->sz = sz(n->l) + 1 + sz(n->r);
    n->sum = getsum(n->l) + n->val + getsum(n->r);
    return make_pair(n, r);
}
 
node* merge(node* l, node* r){
    if(!l || !r) return l ? l : r;
    if(l->prior > r->prior){
        l->r = merge(l->r, r);
        l->sz = sz(l->l) + 1 + sz(l->r);
        l->sum = getsum(l->l) + l->val + getsum(l->r);
        return l;
    }
    r->l = merge(l, r->l);
    r->sz = sz(r->l) + 1 + sz(r->r);
    r->sum = getsum(r->l) + r->val + getsum(r->r);
    return r;
}
 
void add(node* &root, ll val){
    node* to_add = new node(val);
    if(!root){ root = to_add; return;}
    auto [l, r] = split(root, val);
    root = merge(merge(l, to_add), r);
}
 
void cleanup(node* n){if(n){ cleanup(n->l); cleanup(n->r); delete n; }}
 
node* erase(node* n, ll val){
    assert(n);
    //cerr<<n->val<<nl;
    if(n->val == val){
        auto to_ret = merge(n->l, n->r);
        delete n;
        return to_ret;
    }
    if(n->val < val){
        n->r = erase(n->r, val);
        n->sz = sz(n->l) + 1 + sz(n->r);
        n->sum = getsum(n->l) + n->val + getsum(n->r);
        return n;
    }
    n->l = erase(n->l, val);
    n->sz = sz(n->l) + 1 + sz(n->r);
    n->sum = getsum(n->l) + n->val + getsum(n->r);
    return n;
}
 
void inorder(node* n, int depth=0){
    //cerr<<n<<nl;
    if(n){
        inorder(n->l, depth+1);
        //ll v1 = max(inorder(n->l, depth+1).first, n->val);
        cerr<<n->val<<' '<<depth<<' '<<n->sz<<' '<<n->sum<<nl;
        //ll v2 = max(inorder(n->r, depth+1), n->val);
        inorder(n->r, depth+1);
        //assert(v1 <= n->val);
        //assert(n->val <= v2);
        //return {v1, v2};
    }
    /*else{
        return {-inf, inf};
    }*/
}
 
ll smallest(node *n){
    if(!n) return inf;
    if(n->l) return smallest(n->l);
    return n->val;
}
 
ll greatest(node *n){
    if(!n) return -inf;
    if(n->r) return greatest(n->r);
    return n->val;
}
 
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    srand(time(NULL));
    int n;
    cin>>n;
    node * root = nullptr;
    for(int i=0; i<n; i++){
        ll val;
        cin>>val;
        add(root, val);
    }
    //inorder(root, 0);
    //cerr<<nl;
    int q;
    cin>>q;
    while(q--){
        int op;
        cin>>op;
        if(op == 1){
            ll s, k;
            cin>>s>>k;
            ll start_s = s;
            int res = 0;
            vector<node*> eaten;
            auto [can_eat, cannot] = split(root, s);
            //inorder(can_eat);
            while(s < k){
                if(getsum(can_eat) < min(k, smallest(cannot)+1) - s){
                    res = -1;
                    break;
                }
                ll target = min(k, smallest(cannot)+1) - s;
                assert(target);
                LOG(target);
                auto [left, eaten_now] = split_sum(can_eat, target);
                res += sz(eaten_now);
                s += getsum(eaten_now);
                eaten.push_back(eaten_now);
                auto [now_can, still_cant] = split(cannot, s);
                can_eat = merge(left, now_can);
                cannot = still_cant;
            }
            cout<<res<<nl;
            node* recr = merge(can_eat, cannot);
            while(eaten.size()){
                auto[sm, gt] = split(recr, smallest(eaten.back())+1);
                //cerr<<greatest(sm)<<' '<<smallest(eaten.back())<<' '<<greatest(eaten.back())<<' '<<smallest(gt)<<nl;
                assert(smallest(eaten.back()) >= greatest(sm));
                assert(smallest(gt) >= greatest(eaten.back()));
                recr = merge(merge(sm, eaten.back()), gt);
                eaten.pop_back();
            }
            root = recr;
        }
        if(op == 2){
            ll val;
            cin>>val;
            add(root, val);
        }
        if(op == 3){
            ll val;
            cin>>val;
            LOG(val);
            root = erase(root, val);
        }
        LOG(q);
        //inorder(root);
    }
    cleanup(root);
    return 0;
}