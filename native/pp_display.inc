namespace {
const U dark=0xff121212,cell=0xff232323,rule=0xff484848,grey=0xffaaaaaa,white=0xffeeeeee;
void line(int a,int b,int y,U ink){
    if(y<0||y>=220||a>b||a>=480||b<0)return;
    int start[2]={(a<0?0:a)*1024,y*1024},end[2]={(b>479?479:b)*1024,y*1024};
    stock<void(int*,int*,const U*)>(0x8d51f97e)(start,end,&ink);
}
void rect(int x,int y,int w,int h,U c){for(int i=0;i<h;++i)line(x,x+w-1,y+i,c);}
const u8 letters[][5]={
{62,81,73,69,62},{0,66,127,64,0},{66,97,81,73,70},{33,65,69,75,49},
{24,20,18,127,16},{39,69,69,69,57},{60,74,73,73,48},{1,113,9,5,3},
{54,73,73,73,54},{6,73,73,41,30},{126,17,17,17,126},{127,73,73,73,54},
{62,65,65,65,34},{127,65,65,34,28},{127,73,73,73,65},{127,9,9,9,1},
{62,65,73,73,122},{127,8,8,8,127},{0,65,127,65,0},{32,64,65,63,1},
{127,8,20,34,65},{127,64,64,64,64},{127,2,12,2,127},{127,4,8,16,127},
{62,65,65,65,62},{127,9,9,9,6},{62,65,81,33,94},{127,9,25,41,70},
{38,73,73,73,50},{1,1,127,1,1},{63,64,64,64,63},{31,32,64,32,31},
{63,64,56,64,63},{99,20,8,20,99},{7,8,112,8,7},{97,81,73,69,67},
{32,16,8,4,2},{8,8,8,8,8},{0,0,0,0,0}};
void text(int x,int y,const char* s,U ink,int scale=1){
    for(;*s;++s,x+=6*scale){
        char c=*s;if(c>='a'&&c<='z')c-='a'-'A';
        unsigned id=c>='0'&&c<='9'?c-'0':c>='A'&&c<='Z'?c-'A'+10:c=='/'?36:c=='-'?37:38;
        for(int row=0;row<7;++row)for(int col=0;col<5;){
            if(!(letters[id][col]&(1<<row))){++col;continue;}
            int first=col++;while(col<5&&(letters[id][col]&(1<<row)))++col;
            rect(x+first*scale,y+row*scale,(col-first)*scale,scale,ink);
        }
    }
}
const char* labels[]={"1/4","1/2","3/4","1","2","3","4","5","6","7","8","12","16"};
void draw_shift(const Pass* pass){
    text(138,49,"K2 SHIFT 1/16",grey);
    if(!pass || !shift_ticks){text(138,66,"RAW",white);return;}
    int amount=int(shift_ticks);
    if(shift_ticks>pass->length/2)amount-=int(pass->length);
    char value[8]={};
    int pos=6;
    unsigned n=unsigned(amount<0?-amount:amount);
    do{value[--pos]=char('0'+n%10);n/=10;}while(n);
    if(amount<0)value[--pos]='-';
    text(138,66,value+pos,white);
    text(138+(6-pos)*6+5,66,"TICKS",grey);
}
}
void pp_draw(){
    if((pending || opened) && !playing())pp_update();
    if(!opened){
        if(ready && system_page()){
            rect(288,198,177,17,dark);
            text(292,203,"PRINT PLAYER / HOLD TEMPO",white);
        }
        return;
    }
    rect(0,0,480,220,dark);text(20,12,"PRINT PLAYER",white,2);
    text(357,17,settings?"SETTINGS":"INSTRUMENT",grey);line(20,459,38,rule);
    if(settings){
        text(24,56,"Capture",white,2);text(378,56,listen?"ON":"OFF",white,2);
        line(20,459,85,rule);text(24,99,"Pass size",white,2);text(364,99,labels[setting],white,2);
        text(407,105,"BARS",grey);text(24,152,"Global for all eight tracks",grey);
        text(20,201,"CAPTURE",white);text(130,201,"SHORTER",grey);text(250,201,"LONGER",grey);text(385,201,"BACK",white);
    }else{
        const char* scopes[]={"CURRENT","ALL","SELECTED"};
        text(20,49,"SCOPE",grey);text(20,64,scopes[scope],white,2);
        for(unsigned t=0;t<8;++t){int x=222+int(t)*30;bool active=tracks()&(1u<<t);
            rect(x,53,25,21,active?white:cell);char s[]={char('1'+t),0};text(x+10,60,s,active?dark:grey);}
        line(20,459,86,rule);const Pass* p=panel_take();draw_shift(p);
        if(p){
            unsigned columns=p->length/(Quarter/4);
            if(columns>64)columns/=4;
            for(unsigned i=0;i<columns;++i){
                int left=i*432/columns,right=(i+1)*432/columns;
                rect(20+left,102,right-left-1,64,i%2?cell:0xff1a1a1a);
            }
            unsigned lo=127,hi=0;
            for(unsigned t=0;t<8;++t)if(tracks()&(1u<<t))
                for(unsigned i=0;i<p->lanes[t].count;++i){const auto& n=p->lanes[t].notes[i];if(n.length){
                    if(n.gate.key<lo)lo=n.gate.key;
                    if(n.gate.key>hi)hi=n.gate.key;}}
            for(unsigned t=0;t<8;++t)if(tracks()&(1u<<t))for(unsigned i=0;i<p->lanes[t].count;++i){
                const auto& n=p->lanes[t].notes[i];if(!n.length)continue;
                int left=n.start*432/p->length;
                const U end=n.start+n.length;
                int right=(end>p->length?p->length:end)*432/p->length;
                int y=lo==hi?133:105+(hi-n.gate.key)*54/(hi-lo);
                U ink=t==origin?white:grey;
                rect(20+left,y,right>left?right-left:1,3,ink);
                if(end>p->length){
                    int tail=(end-p->length)*432/p->length;
                    rect(20,y,tail?tail:1,3,ink);
                }
            }
            if(preview.playing)rect(20+preview.phase*432/p->length,102,1,64,0xffe53640);
        }else text(24,130,"First pass incomplete",grey,2);
        text(20,201,"SCOPE",white);text(130,201,shift_held()?"UNDO":"SETTINGS",grey);text(250,201,preview.playing?"STOP":"AUDITION",grey);
        text(385,201,"PRINT",white);
    }
    line(20,459,190,rule);if(status)text(24,174,status,white);
}
