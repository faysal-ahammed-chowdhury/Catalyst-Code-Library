using T=double; //ll
inline bool isZero(T x) {return fabs(x)<eps;}
inline bool isZero(T x) {return x==0;}
int Gauss(vector<vector<T>> a, vector<T>& ans, vector<uint64_t>& basis){
  int n=(int)a.size(), m=(int)a[0].size()-1;
  vector<int>pos(m,-1);
  T det=1;
  int rank=0, free_var=0;
  for(int col=0, row=0; col<m && row<n; ++col){
    int mx=row;
    for(int i=row; i<n; ++i){
      if(abs(a[i][col]) > abs(a[mx][col])){mx=i;}
    }
    if(isZero(a[mx][col])){
      det=0; continue;
    }
    for(int j=col; j<=m; ++j){
      swap(a[row][j], a[mx][j]);
    }
    if(row!=mx){det=sub(0,det);}
    det=mul(det,a[row][col]);
    pos[col]=row;
    T iv=inv(a[row][col]);
    for(int i=0; i<n; ++i){
      if(i!=row && !isZero(a[i][col])){
        T c = mul(a[i][col], iv);
        for(int j=col; j<=m; ++j){
          if(!isZero(a[row][j])){
            a[i][j] = sub(a[i][j], mul(a[row][j], c));
          }
        }
      }
    }
    ++row; ++rank;
  }
  ans.assign(m, 0);
  for(int i=0; i<m; ++i){
    if(pos[i]==-1){free_var++;}
    else{ans[i] = mul(a[pos[i]][m], inv(a[pos[i]][i]));}
  }
  for(int i=0; i<n; ++i){
    T sum=0;
    for(int j=0; j<m; ++j){
      sum= add(sum, mul(ans[j], a[i][j]));
    }
    if(!isZero(sub(sum, a[i][m]))){
      return -1; // no solution
    }
  }
  basis->clear();
  for(int f=0; f<m; ++f){
    if(pos[f] == -1){
      uint64_t mask = (1ULL << f);
      for(int c=0; c<m; ++c){
        if(pos[c]!=-1 && !isZero(a[pos[c]][f])){
          mask |= (1ULL << c);
        }
      }
      basis->push_back(mask);
    }
  }
  return free_var;
}//-1= NoSol, 0=uniqSol, >0=FreeVarCnt