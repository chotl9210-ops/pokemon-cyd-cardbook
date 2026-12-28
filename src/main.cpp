// Pokemon card book for ESP32 CYD (ST7789 320x240 landscape)
// Sprites: SD /poke/NNNN.bin (+ NNNNfK.bin forms), 48x48 RGB565 LE, magenta 0xF81F = transparent
// Collection: SD /poke/collection.bin
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <Preferences.h>
#include "forms.h"

// CYD (ESP32-2432S028R) standard pins. TFT pins are in platformio.ini (Cc's).
#define TOUCH_CS 33
#define TOUCH_IRQ 36
#define TOUCH_CLK 25
#define TOUCH_MISO 39
#define TOUCH_MOSI 32
#define SD_CS 5
#define SD_CLK 18
#define SD_MISO 19
#define SD_MOSI 23

TFT_eSPI tft;
SPIClass touchSPI(VSPI);
XPT2046_Touchscreen ts(TOUCH_CS); // no IRQ, Z-mode like weather CYD
SPIClass sdSPI(VSPI);

static const uint16_t BG=0x1082, CARD=0x2104, CARD_OWN=0x2A69, FG=0xFFFF, DIM=0xBDF7, ACC=0xFDE0, KEY=0xF81F;
static uint16_t spr[48*48];
// sprite cache: only load from SD when changed/not cached (9 slots = one page)
static uint16_t sprCache[9][48*48];
static int cacheIdx[9]={-1,-1,-1,-1,-1,-1,-1,-1,-1};
static bool cacheDim[9]={0};
static int cacheNext=0;
struct Rec{uint8_t nq;uint8_t sq;uint8_t flags;uint8_t r;};
static Rec recs[POKE_COUNT];
static bool dirty=false; static bool saveMismatch=false; static uint32_t dirtyAt=0;
static int page=0, detail=-1;
static bool showMissing=false, showForms=false;
static const int PER=9, COLS=3, ROWS=3; // one page 9 only
static const int BASE_COUNT=1025; // grid only 1025, forms switch in detail
static const int GEN_START[9]={1,152,252,387,494,650,722,810,906};
static int calX0=233,calX1=3779,calY0=333,calY1=3792; // Cc weather CYD cal

PokeEntry entryAt(int i){PokeEntry e; memcpy_P(&e,&POKE_ENTRIES[i],sizeof(e)); return e;}
int baseIdx(int num){for(int i=0;i<POKE_COUNT;i++){PokeEntry e=entryAt(i);if(e.num==num&&e.form==0)return i;}return num-1;}
bool visibleEntry(int i){PokeEntry e=entryAt(i); if(showForms&&!e.form)return false; if(!showForms&&e.form)return false; if(showMissing&&(recs[i].nq||recs[i].sq))return false; return true;}
int visibleCount(){int c=0;for(int i=0;i<POKE_COUNT;i++)if(visibleEntry(i))c++;return c;}
int visibleAt(int pos){for(int i=0;i<POKE_COUNT;i++)if(visibleEntry(i)){if(pos==0)return i;pos--;}return -1;}
int pages(){int c=visibleCount();return c?(c+PER-1)/PER:1;}
int ownedCount(){int c=0;for(int i=0;i<POKE_COUNT;i++)if(recs[i].nq||recs[i].sq)c++;return c;}
int ownedInMode(){int c=0;for(int i=0;i<POKE_COUNT;i++)if((bool)entryAt(i).form==showForms&&(recs[i].nq||recs[i].sq))c++;return c;}

static int busOwner=0; // 1=touch 2=SD, both VSPI different pins
void ensureSD(){if(busOwner==2)return; touchSPI.end(); sdSPI.begin(SD_CLK,SD_MISO,SD_MOSI,SD_CS); SD.begin(SD_CS,sdSPI); busOwner=2;}
void ensureTouch(){if(busOwner==1)return; sdSPI.end(); touchSPI.begin(TOUCH_CLK,TOUCH_MISO,TOUCH_MOSI,TOUCH_CS); ts.begin(touchSPI); ts.setRotation(1); busOwner=1;}
void saveCollection(){if(saveMismatch){Serial.println("[Poke] save blocked: collection.bin count mismatch");dirty=false;return;} ensureSD();
  File f=SD.open("/poke/collection.bin",FILE_WRITE); if(!f)return;
  uint32_t magic=0x504F4B45; uint16_t ver=1,cnt=POKE_COUNT;
  f.write((uint8_t*)&magic,4); f.write((uint8_t*)&ver,2); f.write((uint8_t*)&cnt,2);
  f.write((uint8_t*)recs,sizeof(recs)); f.close(); dirty=false;
  Serial.println("[Poke] collection saved");
}
void loadCollection(){ensureSD();
  memset(recs,0,sizeof(recs));
  File f=SD.open("/poke/collection.bin"); if(!f)return;
  uint32_t magic=0;uint16_t ver=0,cnt=0;
  f.read((uint8_t*)&magic,4);f.read((uint8_t*)&ver,2);f.read((uint8_t*)&cnt,2);
  Serial.printf("[Poke] collection.bin cnt=%d expect=%d size=%d\n",cnt,POKE_COUNT,(int)f.size());
  if(magic==0x504F4B45&&ver==1){if(cnt!=POKE_COUNT)saveMismatch=true; int n=min((int)cnt,(int)POKE_COUNT);f.read((uint8_t*)recs,n*sizeof(Rec));}
  f.close();
}
bool loadSprite(int idx,bool dim){
  for(int s=0;s<9;s++)if(cacheIdx[s]==idx&&cacheDim[s]==dim){memcpy(spr,sprCache[s],sizeof(spr));return true;}
  PokeEntry e=entryAt(idx); char path[24];
  if(e.form)snprintf(path,sizeof(path),"/poke/%04df%d.bin",e.num,e.form);
  else snprintf(path,sizeof(path),"/poke/%04d.bin",e.num);
  ensureSD(); File f=SD.open(path); if(!f)return false;
  size_t got=f.read((uint8_t*)spr,sizeof(spr)); f.close();
  if(got!=sizeof(spr))return false;
  if(dim)for(int i=0;i<48*48;i++)if(spr[i]!=KEY)spr[i]=((spr[i]>>1)&0x7BEF);
  int s=cacheNext; cacheNext=(cacheNext+1)%9;
  memcpy(sprCache[s],spr,sizeof(spr)); cacheIdx[s]=idx; cacheDim[s]=dim;
  return true;
}
void drawSprite(int idx,int x,int y,bool dim){
  if(loadSprite(idx,dim)){tft.setSwapBytes(true);tft.pushImage(x,y,48,48,spr,KEY);tft.setSwapBytes(false);}
  else{tft.drawRect(x,y,48,48,DIM);tft.setTextColor(DIM);tft.setTextDatum(MC_DATUM);tft.drawString("?",x+24,y+24,2);}
}
void btn(int x,int y,int w,int h,const char*label,uint16_t col=0x39E7){
  tft.fillRoundRect(x,y,w,h,5,col);tft.setTextColor(FG);tft.setTextDatum(MC_DATUM);tft.drawString(label,x+w/2,y+h/2,2);
}
void drawGrid(){
  if(page>=pages())page=pages()-1; if(page<0)page=0; // e.g. last MISS item just owned in detail
  tft.fillScreen(BG);
  tft.setTextColor(ACC);tft.setTextDatum(ML_DATUM);
  char t[48];snprintf(t,sizeof(t),"%d/%d",ownedInMode(),showForms?POKE_COUNT-BASE_COUNT:BASE_COUNT);
  tft.drawString(t,8,14,2);
  btn(70,2,72,24,showMissing?"MISS*":"MISS",showMissing?0xA800:0x39E7);
  btn(146,2,72,24,showForms?"FORM*":"FORM",showForms?0xA800:0x39E7);
  btn(222,2,96,24,"GEN >");
  for(int i=0;i<PER;i++){
    int idx=visibleAt(page*PER+i); if(idx<0)break;
    int cx=28+(i%COLS)*92, cy=30+(i/COLS)*62;
    bool own=recs[idx].nq||recs[idx].sq;
    tft.fillRoundRect(cx,cy,84,58,6,own?CARD_OWN:CARD);
    if(own)tft.drawRoundRect(cx,cy,84,58,6,ACC);
    drawSprite(idx,cx+18,cy+2,!own);
    PokeEntry e=entryAt(idx); char n[12];
    if(e.form)snprintf(n,sizeof(n),"#%dF%d",e.num,e.form); else snprintf(n,sizeof(n),"#%d",e.num);
    tft.setTextColor(own?FG:DIM);tft.setTextDatum(BC_DATUM);tft.drawString(n,cx+42,cy+57,1);
    if(recs[idx].sq){tft.fillCircle(cx+77,cy+7,4,0xFFE0);} // shiny dot
  }
  btn(4,218,70,20,"< PREV"); btn(246,218,70,20,"NEXT >");
  char p[24];snprintf(p,sizeof(p),"%d / %d",page+1,pages());
  tft.setTextColor(FG);tft.setTextDatum(MC_DATUM);tft.drawString(p,160,228,2);
}
void drawDetail(){
  int idx=detail; PokeEntry e=entryAt(idx);
  tft.fillScreen(BG); btn(4,4,64,26,"< BACK");
  char t[24]; if(e.form)snprintf(t,sizeof(t),"#%d  FORM %d",e.num,e.form); else snprintf(t,sizeof(t),"#%d",e.num);
  tft.setTextColor(ACC);tft.setTextDatum(ML_DATUM);tft.drawString(t,78,17,4);
  bool own=recs[idx].nq||recs[idx].sq;
  tft.fillRoundRect(10,44,160,160,8,own?CARD_OWN:CARD);
  if(loadSprite(idx,!own)){
    // 3x nearest-neighbour upscale 48 -> 144
    for(int y=0;y<48;y++)for(int x=0;x<48;x++){uint16_t c=spr[y*48+x];if(c!=KEY)tft.fillRect(18+x*3,52+y*3,3,3,c);}
  }
  // form switch (same num entries are adjacent)
  bool hasForm=(idx>0&&entryAt(idx-1).num==e.num)||(idx+1<POKE_COUNT&&entryAt(idx+1).num==e.num);
  if(hasForm){btn(182,44,62,30,"< FORM");btn(250,44,62,30,"FORM >");}
  const char*names[2]={"NORMAL","SHINY"};
  for(int k=0;k<2;k++){
    int y=92+k*58; uint8_t q=k?recs[idx].sq:recs[idx].nq;
    tft.setTextColor(k?0xFFE0:FG);tft.setTextDatum(ML_DATUM);tft.drawString(names[k],182,y,2);
    btn(182,y+8,34,34,"-",q?0x39E7:0x2104);
    char qs[8];snprintf(qs,sizeof(qs),"%d",q);
    tft.setTextColor(FG);tft.setTextDatum(MC_DATUM);tft.drawString(qs,247,y+25,4);
    btn(278,y+8,34,34,"+");
  }
  tft.setTextColor(DIM);tft.setTextDatum(BL_DATUM);tft.drawString("qty 0 = not owned",182,232,1);
}
void redraw(){ if(detail>=0)drawDetail(); else drawGrid(); }

bool readTouch(int&x,int&y){
  ensureTouch(); TS_Point p=ts.getPoint();
  static uint32_t lastLog=0; if(millis()-lastLog>1000){lastLog=millis();Serial.printf("[TouchRaw] x=%d y=%d z=%d\n",p.x,p.y,p.z);}
  if(p.z<10||p.z>4000)return false;
  x=map(p.x,calX0,calX1,0,320)+4; y=map(p.y,calY0,calY1,0,240)-1;
  x=constrain(x,0,319); y=constrain(y,0,239); Serial.printf("[Touch] %d %d z=%d\n",x,y,p.z); return true;
}
void calibrate(){
  const int pts[4][2]={{16,16},{303,16},{303,223},{16,223}}; int rx[4],ry[4];
  for(int i=0;i<4;i++){
    tft.fillScreen(BG);tft.setTextColor(FG);tft.setTextDatum(MC_DATUM);
    tft.drawString("TOUCH THE DOT",160,120,2);
    tft.fillCircle(pts[i][0],pts[i][1],6,ACC);
    {int tx,ty;while(!readTouch(tx,ty))delay(20);}
    delay(80); TS_Point p=ts.getPoint(); rx[i]=p.x; ry[i]=p.y;
    {int tx,ty;while(readTouch(tx,ty))delay(20);} delay(200);
  }
  calX0=(rx[0]+rx[3])/2; calX1=(rx[1]+rx[2])/2;
  calY0=(ry[0]+ry[1])/2; calY1=(ry[2]+ry[3])/2;
  // expand from dot positions to screen edges
  calX0-=(calX1-calX0)*16/287; calX1+=(calX1-calX0)*16/287;
  calY0-=(calY1-calY0)*16/207; calY1+=(calY1-calY0)*16/207;
  Preferences pr;pr.begin("poke",false);
  pr.putInt("x0",calX0);pr.putInt("x1",calX1);pr.putInt("y0",calY0);pr.putInt("y1",calY1);pr.end();
  Serial.printf("[Poke] cal %d %d %d %d\n",calX0,calX1,calY0,calY1);
}
void handleTouch(int x,int y){
  if(detail<0){
    if(y<28&&x>=70&&x<142){showMissing=!showMissing;page=0;redraw();return;}
    if(y<28&&x>=146&&x<218){showForms=!showForms;page=0;redraw();return;}
    if(y<28&&x>=222){ // GEN: next generation after the last one visible on this page
      // (using the page's first number got stuck: page 145-153 kept targeting 152)
      int vc=visibleCount(); if(!vc)return;
      int lastPos=page*PER+PER-1; if(lastPos>=vc)lastPos=vc-1;
      int lastIdx=visibleAt(lastPos); int cur=lastIdx>=0?entryAt(lastIdx).num:1, target=1;
      for(int g=0;g<9;g++)if(GEN_START[g]>cur){target=GEN_START[g];break;}
      int pos=0; for(int i=0;i<POKE_COUNT;i++)if(visibleEntry(i)){if(entryAt(i).num>=target)break;pos++;}
      page=(pos>=vc)?0:pos/PER; // no visible entry in/after that gen (e.g. FORM): wrap to start
      redraw();return;
    }
    if(y>=218){ if(x<74&&page>0)page--; else if(x>=246&&page<pages()-1)page++; redraw();return; }
    if(y>=30&&y<216){
      int col=(x-28)/92,row=(y-30)/62; if(col<0||col>=COLS||row<0||row>=ROWS||x<28)return;
      if(x-(28+col*92)>=84||y-(30+row*62)>=58)return; // gap between cards: no hit
      int idx=visibleAt(page*PER+row*COLS+col); if(idx>=0){detail=idx;redraw();}
    }
    return;
  }
  int idx=detail;
  if(y<34&&x<72){detail=-1;redraw();return;}
  if(y>=44&&y<74&&x>=182){
    int dir=(x<247)?-1:1, ni=idx+dir;
    if(ni>=0&&ni<POKE_COUNT&&entryAt(ni).num==entryAt(idx).num){detail=ni;redraw();}
    return;
  }
  for(int k=0;k<2;k++){
    int by=92+k*58+8; if(y<by||y>=by+34)continue;
    uint8_t&q=k?recs[idx].sq:recs[idx].nq;
    if(x>=182&&x<216&&q>0)q--;
    else if(x>=278&&q<99)q++;
    else continue;
    dirty=true;dirtyAt=millis();drawDetail();return;
  }
}
void setup(){
  Serial.begin(115200);
  tft.init();tft.setRotation(1);tft.fillScreen(BG);
  touchSPI.begin(TOUCH_CLK,TOUCH_MISO,TOUCH_MOSI,TOUCH_CS);
  ts.begin(touchSPI);ts.setRotation(1);busOwner=1;
  // use Cc weather CYD cal 233-3779 / 333-3792, ignore old saved values
  touchSPI.end();
  sdSPI.begin(SD_CLK,SD_MISO,SD_MOSI,SD_CS);
  if(!SD.begin(SD_CS,sdSPI)){
    tft.setTextColor(FG);tft.setTextDatum(MC_DATUM);
    tft.drawString("SD CARD NOT FOUND",160,110,2);
    tft.drawString("put /poke on SD, reboot",160,135,2);
    Serial.println("[Poke] SD fail"); return;
  }
  busOwner=2; loadCollection(); redraw();
  Serial.printf("[Poke] ready %d entries owned %d\n",POKE_COUNT,ownedCount());
}
void loop(){
  int x,y;
  if(readTouch(x,y)){
    long sx=x,sy=y; int n=1,tx,ty;
    while(readTouch(tx,ty)){sx+=tx;sy+=ty;n++;delay(15);}
    handleTouch(sx/n,sy/n); delay(60);
  }
  if(dirty&&millis()-dirtyAt>2000)saveCollection(); // debounce: write SD once after edits settle
  delay(20);
}
