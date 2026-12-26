#include "chess.h"
#ifdef CHESS_TINY_PROFILE
#define ON(s) (!((s)&0x88))
#else
#define ON(s) ((unsigned)(s)<128u&&!((s)&0x88))
#endif
static void zero_bytes(void *ptr,size_t n){unsigned char *p=ptr;while(n--)*p++=0;}
static size_t text_length(const char *s){size_t n=0;while(s[n])n++;return n;}
static char *text_copy(char *d,const char *s){char *r=d;while((*d++=*s++));return r;}
static int text_equal(const char *a,const char *b){while(*a&&*a==*b){a++;b++;}return (unsigned char)*a==(unsigned char)*b;}
static int lower_ascii(unsigned char c){return c|32;}
static char *next_field(char **cursor){
    char *p=*cursor,*start;
    while(*p==' '||*p=='\t'||*p=='\r'||*p=='\n')p++;
    if(!*p){*cursor=p;return 0;}
    start=p;
    while(*p&&*p!=' '&&*p!='\t'&&*p!='\r'&&*p!='\n')p++;
    if(*p)*p++=0;
    *cursor=p;
    return start;
}
static unsigned parse_decimal(const char *s,int *ok){
    unsigned value=0;
    if(!*s){*ok=0;return 0;}
    while(*s){
        unsigned d=(unsigned)(*s++-'0');
        if(d>9||value>(0xffffffffu-d)/10u){*ok=0;return 0;}
        value=value*10u+d;
    }
    *ok=1;return value;
}
static const signed char knight[]={-33,-31,-18,-14,14,18,31,33};
static const signed char kingdir[]={-17,-16,-15,-1,1,15,16,17};
static const signed char bishop[]={-17,-15,15,17};
static const signed char rook[]={-16,-1,1,16};
static int absp(int p){return p<0?-p:p;}
static int fileof(int s){return s&7;}
static int rankof(int s){return s>>4;}
static int pchar(char c){
    switch(lower_ascii((unsigned char)c)){
    case 'p':return 1;case 'n':return 2;case 'b':return 3;
    case 'r':return 4;case 'q':return 5;case 'k':return 6;default:return 0;
    }
}
void chess_start(ChessPosition*p){
    if(!p)return;
    static const int back[8]={4,2,3,5,6,3,2,4};
    zero_bytes(p,sizeof(*p));p->side=1;p->castle=15;p->ep=-1;
#ifndef CHESS_TINY_PROFILE
    p->fullmove=1;
#endif
    for(int f=0;f<8;f++){p->board[f]=back[f];p->board[16+f]=1;p->board[96+f]=-1;p->board[112+f]=-back[f];}
}
static int parse_fen_buffer(ChessPosition*p,char*buf){
    char *cursor,*tok;
    int rank=7,file=0,wk=0,bk=0,ok;
    zero_bytes(p,sizeof(*p));p->ep=-1;
#ifndef CHESS_TINY_PROFILE
    p->fullmove=1;
#endif
    cursor=buf;tok=next_field(&cursor);if(!tok)return 0;
    for(const char*q=tok;*q;q++){
        if(*q=='/'){if(file!=8||rank==0)return 0;rank--;file=0;}
        else if(*q>='1'&&*q<='8')file+=*q-'0';
        else{int v=pchar(*q);if(!v||file>=8||rank<0)return 0;p->board[rank*16+file++]=(int8_t)((*q&32)?-v:v);}
        if(file>8)return 0;
    }
    if(rank!=0||file!=8)return 0;
    tok=next_field(&cursor);if(!tok||(!text_equal(tok,"w")&&!text_equal(tok,"b")))return 0;
    p->side=tok[0]=='w'?1:-1;
    tok=next_field(&cursor);if(!tok)return 0;
    if(!text_equal(tok,"-"))for(;*tok;tok++){
        if(*tok=='K')p->castle|=1;else if(*tok=='Q')p->castle|=2;
        else if(*tok=='k')p->castle|=4;else if(*tok=='q')p->castle|=8;else return 0;
    }
    tok=next_field(&cursor);if(!tok)return 0;
    if(!text_equal(tok,"-")){
        if(tok[0]<'a'||tok[0]>'h'||(tok[1]!='3'&&tok[1]!='6')||tok[2])return 0;
        p->ep=(int8_t)((tok[1]-'1')*16+tok[0]-'a');
    }
    tok=next_field(&cursor);if(tok){unsigned value=parse_decimal(tok,&ok);if(!ok)return 0;
#ifndef CHESS_TINY_PROFILE
        p->halfmove=value;
#endif
    }
    tok=next_field(&cursor);if(tok){unsigned value=parse_decimal(tok,&ok);if(!ok||!value)return 0;
#ifndef CHESS_TINY_PROFILE
        p->fullmove=value;
#endif
    }
    for(int s=0;s<128;s++)if(ON(s)){wk+=p->board[s]==6;bk+=p->board[s]==-6;}
    return wk==1&&bk==1;
}
int chess_parse_fen(ChessPosition*p,const char*fen){
    char buf[256];
    ChessPosition parsed;
    if(!p||!fen||text_length(fen)>=sizeof(buf))return 0;
    text_copy(buf,fen);
    if(!parse_fen_buffer(&parsed,buf))return 0;
    *p=parsed;
    return 1;
}
int chess_parse_fen_mutable(ChessPosition*p,char*fen){
#ifdef CHESS_TINY_PROFILE
    /* The standalone CLI owns this input buffer and exits on parse failure. */
    return p&&fen&&parse_fen_buffer(p,fen);
#else
    return chess_parse_fen(p,fen);
#endif
}
static int attacked(const ChessPosition*p,int sq,int by){
    for(int f=0;f<128;f++)if(ON(f)&&p->board[f]*by>0){
        int k=absp(p->board[f]);
        if(k==1){if(f+by*16-1==sq||f+by*16+1==sq)return 1;continue;}
        if(k==2){for(unsigned i=0;i<8;i++)if(f+knight[i]==sq)return 1;continue;}
        if(k==6){for(unsigned i=0;i<8;i++)if(f+kingdir[i]==sq)return 1;continue;}
        const signed char*ds;unsigned n;
        if(k==3){ds=bishop;n=4;}else if(k==4){ds=rook;n=4;}else{ds=kingdir;n=8;}
        for(unsigned i=0;i<n;i++){int t=f+ds[i];while(ON(t)){if(t==sq)return 1;if(p->board[t])break;t+=ds[i];}}
    }
    return 0;
}
int chess_in_check(const ChessPosition*p,int side){
#ifndef CHESS_TINY_PROFILE
    if(!p||(side!=1&&side!=-1))return 1;
#endif
    int k=-1;for(int s=0;s<128;s++)if(ON(s)&&p->board[s]==side*6){k=s;break;}
    return k<0||attacked(p,k,-side);
}
static void add(ChessMove*a,size_t*n,size_t cap,int f,int t,int promo,int flags){
    if(*n<cap){a[*n]=(ChessMove){(uint8_t)f,(uint8_t)t,(uint8_t)promo,(uint8_t)flags};(*n)++;}
}
static size_t pseudo(const ChessPosition*p,ChessMove*a,size_t cap){
    size_t n=0;int side=p->side;
    for(int f=0;f<128;f++)if(ON(f)&&p->board[f]*side>0){
        int k=absp(p->board[f]);
        if(k==1){
            int step=16*side,t=f+step,final=side>0?7:0;
            if(ON(t)&&!p->board[t]){
                if(rankof(t)==final){add(a,&n,cap,f,t,5,0);add(a,&n,cap,f,t,4,0);add(a,&n,cap,f,t,3,0);add(a,&n,cap,f,t,2,0);}
                else{add(a,&n,cap,f,t,0,0);int u=t+step;if(rankof(f)==(side>0?1:6)&&ON(u)&&!p->board[u])add(a,&n,cap,f,u,0,0);}
            }
            for(int d=-1;d<=1;d+=2){
                t=f+step+d;if(!ON(t))continue;
                if((p->board[t]*side<0&&absp(p->board[t])!=6)||(t==p->ep&&!p->board[t])){
                    int flags=(t==p->ep&&!p->board[t])?CHESS_EP:0;
                    if(rankof(t)==final){add(a,&n,cap,f,t,5,flags);add(a,&n,cap,f,t,4,flags);add(a,&n,cap,f,t,3,flags);add(a,&n,cap,f,t,2,flags);}
                    else add(a,&n,cap,f,t,0,flags);
                }
            }
        }else{
            const signed char*ds;unsigned nd;int slide=0;
            if(k==2){ds=knight;nd=8;}else if(k==3){ds=bishop;nd=4;slide=1;}
            else if(k==4){ds=rook;nd=4;slide=1;}else if(k==5){ds=kingdir;nd=8;slide=1;}
            else{ds=kingdir;nd=8;}
            for(unsigned i=0;i<nd;i++){
                int t=f+ds[i];while(ON(t)){
                    if(p->board[t]*side>0)break;
                    if(absp(p->board[t])!=6)add(a,&n,cap,f,t,0,0);
                    if(p->board[t]||!slide)break;
                    t+=ds[i];
                }
            }
            if(k==6){
                int home=side>0?4:116,kbit=side>0?1:4,qbit=side>0?2:8,rv=side*4;
                if(f==home&&!attacked(p,f,-side)){
                    if((p->castle&kbit)&&p->board[home+3]==rv&&!p->board[home+1]&&!p->board[home+2]&&!attacked(p,home+1,-side)&&!attacked(p,home+2,-side))add(a,&n,cap,f,home+2,0,CHESS_CASTLE);
                    if((p->castle&qbit)&&p->board[home-4]==rv&&!p->board[home-1]&&!p->board[home-2]&&!p->board[home-3]&&!attacked(p,home-1,-side)&&!attacked(p,home-2,-side))add(a,&n,cap,f,home-2,0,CHESS_CASTLE);
                }
            }
        }
    }
    return n;
}
int chess_make(ChessPosition*p,ChessMove m){
#ifndef CHESS_TINY_PROFILE
    int resets;
#endif
#ifdef CHESS_TINY_PROFILE
    if(!ON(m.from)||!ON(m.to))return 0;
    int side=p->side,from=m.from,to=m.to,pc=p->board[from],cap=p->board[to];
    if(!pc)return 0;
    if(!(m.flags&CHESS_EP)&&absp(cap)==6)return 0;
    if(m.flags&CHESS_EP){cap=p->board[to-16*side];if(cap!=-side)return 0;p->board[to-16*side]=0;}
#else
    if(!p||!ON(m.from)||!ON(m.to)||(p->side!=1&&p->side!=-1))return 0;
    int side=p->side,from=m.from,to=m.to,pc=p->board[from],cap=p->board[to];
    resets=0;
    if(!pc||pc*side<=0||cap*side>0||absp(cap)==6)return 0;
    if(m.flags&~(CHESS_EP|CHESS_CASTLE))return 0;
    if(m.flags&CHESS_EP){
        if(absp(pc)!=1||to!=p->ep||cap||!ON(to-16*side))return 0;
        cap=p->board[to-16*side];if(cap!=-side)return 0;
    }
    if(m.promotion&&(absp(pc)!=1||(m.promotion!=2&&m.promotion!=3&&m.promotion!=4&&m.promotion!=5)||(rankof(to)!=(side>0?7:0))))return 0;
    if(absp(pc)==1&&rankof(to)==(side>0?7:0)&&!m.promotion)return 0;
    resets=(absp(pc)==1||cap||(m.flags&CHESS_EP));
    if(!resets&&p->halfmove==~0u)return 0;
    if(side<0&&p->fullmove==~0u)return 0;
    if(m.flags&CHESS_CASTLE){
        int home=side>0?4:116;
        if(pc!=side*6||from!=home||(to!=home+2&&to!=home-2))return 0;
    }
    if(m.flags&CHESS_EP)p->board[to-16*side]=0;
#endif
    p->board[to]=m.promotion?(int8_t)(side*m.promotion):(int8_t)pc;p->board[from]=0;
    if(m.flags&CHESS_CASTLE){int rf=to>from?from+3:from-4,rt=to>from?from+1:from-1;p->board[rt]=p->board[rf];p->board[rf]=0;}
    if(pc==6)p->castle&=(uint8_t)~3;
    if(pc==-6)p->castle&=(uint8_t)~12;
    if(absp(pc)==4){if(from==0)p->castle&=(uint8_t)~2;if(from==7)p->castle&=(uint8_t)~1;if(from==112)p->castle&=(uint8_t)~8;if(from==119)p->castle&=(uint8_t)~4;}
    if(absp(cap)==4){if(to==0)p->castle&=(uint8_t)~2;if(to==7)p->castle&=(uint8_t)~1;if(to==112)p->castle&=(uint8_t)~8;if(to==119)p->castle&=(uint8_t)~4;}
    p->ep=(absp(pc)==1&&absp(to-from)==32)?(int8_t)((to+from)/2):-1;
#ifndef CHESS_TINY_PROFILE
    p->halfmove=resets?0:p->halfmove+1;
    if(side<0)p->fullmove++;
#endif
    p->side=(int8_t)-side;
    return 1;
}
size_t chess_legal_moves(const ChessPosition*p,ChessMove*out,size_t cap){
#ifndef CHESS_TINY_PROFILE
    if(!p||(!out&&cap)||(p->side!=1&&p->side!=-1))return 0;
#endif
    ChessMove tmp[256];size_t n=pseudo(p,tmp,256),z=0;
    for(size_t i=0;i<n;i++){ChessPosition q=*p;int mover=p->side;if(chess_make(&q,tmp[i])&&!chess_in_check(&q,mover)&&z<cap)out[z++]=tmp[i];}
    return z;
}
int chess_status(const ChessPosition*p){
    if(!p)return CHESS_STALEMATE;
    ChessMove m[256];if(chess_legal_moves(p,m,256)){
#ifndef CHESS_TINY_PROFILE
        return p->halfmove>=100?CHESS_FIFTY_MOVE:CHESS_ONGOING;
#else
        return CHESS_ONGOING;
#endif
    }
    return chess_in_check(p,p->side)?CHESS_CHECKMATE:CHESS_STALEMATE;
}
int chess_bestmove(const ChessPosition*p,ChessMove*out){
#ifndef CHESS_TINY_PROFILE
    if(!p||!out)return 0;
#endif
    ChessMove m[256];size_t n=chess_legal_moves(p,m,256);if(!n)return 0;*out=m[0];return 1;
}
void chess_format_uci(ChessMove m,char out[6]){
#ifndef CHESS_TINY_PROFILE
    if(!out)return;
    if(!ON(m.from)||!ON(m.to)){out[0]=0;return;}
#endif
    out[0]=(char)('a'+fileof(m.from));out[1]=(char)('1'+rankof(m.from));
    out[2]=(char)('a'+fileof(m.to));out[3]=(char)('1'+rankof(m.to));
    if(m.promotion){out[4]=(char)(m.promotion==5?'q':m.promotion==4?'r':m.promotion==3?'b':'n');out[5]=0;}else out[4]=0;
}
int chess_find_uci(const ChessPosition*p,const char*uci,ChessMove*out){
    if(!p||!uci)return 0;
    ChessMove m[256];char s[6];size_t n=chess_legal_moves(p,m,256);
    for(size_t i=0;i<n;i++){chess_format_uci(m[i],s);if(text_equal(s,uci)){if(out)*out=m[i];return 1;}}
    return 0;
}
