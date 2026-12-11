#ifndef COSMOS_TABLET_UI_H
#define COSMOS_TABLET_UI_H

/* CosmOS Tablet Edition home screen.
   Native framebuffer UI following the user's supplied tablet concept:
   scenic wallpaper, compact app rail, search/status header and glass cards.
   The cards are visual shell content; connected services are not implied. */

static void tablet_card(int x,int y,int w,int h,uint32_t fill) {
    roundrect(x+2,y+4,w,h,0x50200B42);
    roundrect(x,y,w,h,fill);
    roundrect(x+1,y+1,w-2,h-2,0x28DCCBFF);
}
static void tablet_icon_tile(int x,int y,int kind) {
    uint32_t bg[8]={0xFF7654D8,0xFF28B8C8,0xFFB56CFF,0xFF5579E8,
                    0xFFB98AFF,0xFF8B5CEB,0xFF45C4B0,0xFF6673A8};
    roundrect(x,y,42,42,bg[kind&7]);
    if(kind==0){ /* CosmOS home mark */
        roundrect(x+11,y+10,20,20,0xFFF4F7FF);
        roundrect(x+15,y+14,12,12,bg[kind&7]);
        aa_circle(x+21,y+21,4,0xFFF4F7FF);
    }else if(kind==1){ /* Browse compass */
        aa_circle(x+21,y+21,14,0xFFF0E9FF);
        aa_circle(x+21,y+21,10,bg[kind&7]);
        aa_circle(x+21,y+21,4,0xFFF0E9FF);
        rect(x+20,y+7,2,28,0xFFF0E9FF);
        rect(x+7,y+20,28,2,0xFFF0E9FF);
    }else if(kind==2){ /* Notes */
        roundrect(x+10,y+7,23,29,0xFFF2ECFF);
        rect(x+15,y+15,13,2,0xFFB56CFF);
        rect(x+15,y+21,13,2,0xFFB56CFF);
        rect(x+15,y+27,9,2,0xFFB56CFF);
    }else if(kind==3){ /* Connect */
        aa_circle(x+21,y+21,13,0xFFE8E3FF);
        aa_circle(x+21,y+21,5,bg[kind&7]);
        rect(x+20,y+7,2,28,bg[kind&7]);
        rect(x+7,y+20,28,2,bg[kind&7]);
    }else if(kind==4){ /* Library */
        roundrect(x+8,y+12,27,23,0xFFEDE5FF);
        roundrect(x+10,y+8,12,7,0xFFEDE5FF);
        rect(x+13,y+19,17,2,0xFFB98AFF);
    }else if(kind==5){ /* Studio */
        aa_circle(x+21,y+21,14,0xFFF1E9FF);
        aa_circle(x+21,y+21,8,bg[kind&7]);
        aa_circle(x+21,y+21,3,0xFFF1E9FF);
    }else if(kind==6){ /* Calendar */
        roundrect(x+9,y+8,25,27,0xFFF1ECFF);
        roundrect(x+9,y+8,25,8,0xFF328D70);
        rect(x+14,y+21,5,3,0xFF328D70);
        rect(x+23,y+21,5,3,0xFF328D70);
        rect(x+14,y+28,5,3,0xFF328D70);
    }else{ /* Settings */
        aa_circle(x+21,y+21,13,0xFFECE7FF);
        aa_circle(x+21,y+21,5,bg[kind&7]);
        rect(x+19,y+5,4,9,0xFFECE7FF);
        rect(x+19,y+28,4,9,0xFFECE7FF);
        rect(x+5,y+19,9,4,0xFFECE7FF);
        rect(x+28,y+19,9,4,0xFFECE7FF);
    }
}
static void tablet_landscape(void) {
    /* Deep violet cosmic gradient with stars and subtle nebula bands. */
    for(uint64_t y=0;y<sh;y++){
        unsigned t=(unsigned)(y*100/(sh?sh:1));
        unsigned r=13+(t*17/100),g=8+(t*7/100),b=35+(t*48/100);
        uint32_t c=0xFF000000u|(r<<16)|(g<<8)|b;
        for(uint64_t x=0;x<sw;x++)pixel((int)x,(int)y,c);
    }
    aa_circle((int)(sw*3/4),(int)(sh*2/5),(int)(sh/12),0xFF7652B8);
    aa_circle((int)(sw/5),(int)(sh*9/10),(int)(sh*2/5),0xFF24134E);
    aa_circle((int)(sw*2/5),(int)(sh*19/20),(int)(sh*2/5),0xFF321B69);
    aa_circle((int)(sw*4/5),(int)(sh*9/10),(int)(sh*2/5),0xFF1B245D);
    rect(0,(int)(sh*83/100),(int)sw,(int)(sh*17/100),0xFF171238);
    /* Tiny stars and violet nebula points across the upper sky. */
    for(int i=0;i<95;i++){
        int sx=(i*7919+37)%(int)sw;
        int sy=(i*3571+19)%(int)(sh*78/100);
        pixel(sx,sy,(i%4)?0xFFBBA7F5:0xFFFFFFFF);
        if(i%9==0)aa_circle(sx,sy,2,0x557B55D8);
    }
    /* Horizon glow. */
    rect(0,(int)(sh*82/100),(int)sw,2,0x806B45B8);
}
static void draw_tablet_home(void) {
    const uint32_t ink=0xFFF2EDFF;
    const uint32_t muted=0xFFB6A9D8;
    const uint32_t glass=0xD91D1640;
    const uint32_t inner=0xD92B2253;
    int side=116, left=side+26, right=(int)sw-24, gap=18;
    int mainw=right-left;
    int top=150;
    int cardh=(int)(sh>820?260:220);
    int col=(mainw-2*gap)/3;
    int lower=top+cardh+20;
    int lowerh=(int)sh-lower-22;
    if(mainw<690){col=(mainw-gap)/2;cardh=205;}
    if(cardh<180)cardh=180;
    tablet_landscape();

    /* Left app rail: colored icon tiles and short, readable labels. */
    tablet_card(12,14,92,(int)sh-28,0xD91A1438);
    const char *nav[8]={"Home","Browse","Canvas","Connect","Library","Studio","Calendar","Settings"};
    for(int i=0;i<8;i++){
        int yy=28+i*75;
        if(i==0)roundrect(19,yy-4,78,68,0xD94B3478);
        tablet_icon_tile(44,yy, i);
        text(24,yy+46,nav[i],i==0?ink:muted,1);
    }
    aa_circle(35,(int)sh-62,12,0xFF7966B4);
    aa_circle(35,(int)sh-62,7,0xFFFFC5EA);
    text(54,(int)sh-73,"Profile",ink,1);
    roundrect(76,(int)sh-74,20,20,0xFF6673A8);
    for(int i=0;i<3;i++)for(int j=0;j<3;j++)aa_circle(81+j*5,(int)sh-69+i*5,1,0xFFFFFFFF);

    /* Header: date and local conditions, centered search, system status. */
    text(left,24,"TUESDAY, MAY 14",ink,1);
    aa_circle(left+7,66,6,0xFFB78BFF);
    text(left+22,54,"72 F  SUNNY",muted,1);
    int searchw=(int)(sw*34/100);if(searchw>390)searchw=390;if(searchw<220)searchw=220;
    int searchx=left+(mainw-searchw)/2;
    tablet_card(searchx,24,searchw,54,0xD92B2253);
    aa_circle(searchx+25,51,7,0xFFC5B4F5);
    aa_circle(searchx+25,51,4,0xFF241A48);
    rect(searchx+30,56,7,2,0xFFC5B4F5);
    text(searchx+48,36,"Search CosmOS or ask Cosmo...",muted,1);
    text(right-206,38,"WIFI   86%   BT",ink,1);
    text(right-72,72,"10:24 AM",muted,1);

    /* Top row: music, weather and daily tasks. */
    tablet_card(left,top,col,cardh,glass);
    text(left+18,top+16,"Now Playing",ink,1);
    text(left+col-34,top+16,"...",muted,1);
    roundrect(left+18,top+58,64,64,0xFF49316F);
    aa_circle(left+50,top+90,23,0xFFB58BDF);
    aa_circle(left+50,top+90,16,0xFF7652B8);
    text(left+96,top+64,"Morning Light",ink,1);
    text(left+96,top+92,"Kiran Vance",muted,1);
    roundrect(left+18,top+144,col-36,5,0xFF554477);
    roundrect(left+18,top+144,(col-36)/2,5,0xFFB28AFF);
    aa_circle(left+18+(col-36)/2,top+146,7,0xFFD5C4FF);
    text(left+18,top+164,"1:42",muted,1);
    text(left+col-62,top+164,"3:15",muted,1);
    aa_circle(left+col/2,top+199,17,0xFF8D6CE0);
    rect(left+col/2-5,top+190,4,18,0xFFFFFFFF);
    rect(left+col/2+3,top+190,4,18,0xFFFFFFFF);

    int wx=left+col+gap;
    tablet_card(wx,top,col,cardh,glass);
    text(wx+18,top+16,"Weather  -  Portland",ink,1);
    aa_circle(wx+64,top+94,24,0xFFB78BFF);
    aa_circle(wx+87,top+105,18,0xFFE6DCFF);
    text(wx+116,top+67,"68",ink,3);
    text(wx+176,top+85,"F",muted,1);
    text(wx+116,top+120,"High 72 / Low 51",muted,1);
    rect(wx+18,top+158,col-36,1,0xFF554477);
    text(wx+20,top+174,"11 AM   1 PM   3 PM   5 PM",muted,1);
    text(wx+20,top+204,"68       71      72      69",ink,1);

    int tx=left+2*(col+gap);
    int taskw=right-tx;
    if(taskw<150)taskw=col;
    tablet_card(tx,top,taskw,cardh,glass);
    text(tx+18,top+16,"Today's Flow",ink,1);
    text(tx+taskw-35,top+16,"+",muted,1);
    const char *tasks[3]={"11:00 AM  Design Walkthrough","12:30 PM  Lunch with Maya","2:00 PM  Review Drafts"};
    for(int i=0;i<3;i++){
        int yy=top+52+i*49;
        roundrect(tx+14,yy,taskw-28,40,inner);
        roundrect(tx+25,yy+12,15,15,0xFFFAFCFD);
        text(tx+50,yy+7,tasks[i],ink,1);
    }
    roundrect(tx+14,top+cardh-42,taskw-28,32,inner);
    text(tx+26,top+cardh-35,"+  Add task",muted,1);

    /* Bottom row: notebook/project list and device/share cards. */
    int workw=(mainw*2)/3-gap/2;
    int sharex=left+workw+gap;
    int sharew=right-sharex;
    if(sharew<170){sharew=mainw/3;workw=mainw-sharew-gap;}
    tablet_card(left,lower,workw,lowerh,glass);
    text(left+18,lower+16,"Notebook  /  Projects",ink,1);
    text(left+workw-72,lower+16,"Search  +",muted,1);
    rect(left+workw/3,lower+52,1,lowerh-68,0xFF51436F);
    const char *folders[3]={"Ideas","Trip Plan","Grocery"};
    for(int i=0;i<3;i++){
        int yy=lower+66+i*48;
        if(i==0)roundrect(left+14,yy-7,workw/3-28,38,0xFF45316D);
        aa_circle(left+29,yy+9,6,i==0?0xFFB78BFF:(i==1?0xFF6F8DDF:0xFFB56CFF));
        text(left+44,yy,folders[i],i==0?ink:muted,1);
    }
    int detail=left+workw/3+18;
    text(detail,lower+66,"Summer Trip Prep",ink,1);
    text(detail,lower+110,"-  Water bottles and snacks",muted,1);
    text(detail,lower+145,"-  Easy trails for clear views",muted,1);
    text(detail,lower+180,"-  Keep a flexible schedule",muted,1);
    roundrect(detail,lower+lowerh-54,72,25,0xFF49356F);
    text(detail+12,lower+lowerh-52,"Travel",muted,1);
    roundrect(detail+82,lower+lowerh-54,82,25,0xFF49356F);
    text(detail+93,lower+lowerh-52,"Planning",muted,1);

    tablet_card(sharex,lower,sharew,lowerh,glass);
    text(sharex+16,lower+16,"Quick Share & Devices",ink,1);
    roundrect(sharex+12,lower+54,sharew-24,58,inner);
    aa_circle(sharex+34,lower+83,12,0xFF7D69C6);
    text(sharex+55,lower+66,"Headphones",ink,1);
    text(sharex+55,lower+91,"Connected",muted,1);
    roundrect(sharex+12,lower+122,sharew-24,58,inner);
    aa_circle(sharex+34,lower+151,12,0xFFB78BFF);
    text(sharex+55,lower+134,"Living Room",ink,1);
    text(sharex+55,lower+159,"Lights On",muted,1);
    roundrect(sharex+12,lower+190,sharew-24,lowerh-204,inner);
    text(sharex+22,lower+204,"Quick Share",ink,1);
    for(int i=0;i<3;i++){
        aa_circle(sharex+34+i*39,lower+253,14,i==0?0xFFB78BFF:(i==1?0xFF42BFC4:0xFF7186E8));
        aa_circle(sharex+34+i*39,lower+249,6,0xFFF0E9FF);
    }
}
#endif
