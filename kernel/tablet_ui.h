#ifndef COSMOS_TABLET_UI_H
#define COSMOS_TABLET_UI_H

/* First native CosmOS Tablet Edition dashboard.
   Draws directly into the Limine framebuffer using the kernel's primitives. */
static void tablet_panel(int x,int y,int w,int h,uint32_t color) {
    roundrect(x,y,w,h,color);
    roundrect(x+1,y+1,w-2,h-2,light_mode?0x24FFFFFF:0x18FFFFFF);
}
static void draw_tablet_home(void) {
    const uint32_t fg=light_mode?0xFF20283A:0xFFF4F2FF;
    const uint32_t muted=light_mode?0xFF667087:0xFFB9B6D2;
    const uint32_t panel=light_mode?0xEAF8FAFF:0xD9272944;
    const uint32_t inner=light_mode?0xFFE8EDF5:0xFF34334F;
    int side=112, left=side+28, right=(int)sw-24, gap=16;
    int mainw=right-left;
    int col=(mainw-2*gap)/3;
    int top=116, cardh=(int)(sh>700?250:210);
    int lower=top+cardh+18;
    int bottom=(int)sh-24;
    int lowerh=bottom-lower;
    if(mainw<500){col=(mainw-gap)/2;cardh=190;}
    background();
    /* Soft top bar and status cluster. */
    roundrect(12,12,(int)sw-24,42,light_mode?0xDDFBFCFF:0xB51A1B32);
    aa_circle(34,33,9,0xFF9B8CFF); aa_circle(34,33,4,0xFFECE8FF);
    text(54,25,"COSMOS",fg,1);
    text(left,25,"TUESDAY  |  YOUR DAY AT A GLANCE",muted,1);
    text((int)sw-208,25,"WIFI     86%     BLUETOOTH",fg,1);

    /* App navigation rail inspired by the supplied concept. */
    roundrect(12,66,88,(int)sh-90,light_mode?0xDDE8EDF6:0xB51A1D38);
    const char *nav[8]={"HOME","BROWSE","NOTES","CONNECT","LIBRARY","STUDIO","CALENDAR","SETTINGS"};
    for(int i=0;i<8;i++){
        int yy=76+i*64;
        if(i==0)roundrect(19,yy,74,62,light_mode?0xFFCCD9F2:0xFF393657);
        icon(37,yy+1,i==0?0:(i==1?1:(i==2?2:(i==7?3:(i==4?0:5)))));
        text(23,yy+39,nav[i],i==0?fg:muted,1);
    }
    text(25,(int)sh-48,"ALL APPS",muted,1);

    /* Three glance cards: music, weather, and today's tasks. */
    tablet_panel(left,top,col,cardh,panel);
    text(left+18,top+18,"NOW PLAYING",fg,1);
    roundrect(left+18,top+54,58,58,0xFF8B705D);
    aa_circle(left+47,top+82,16,0xFFCFB79D);
    text(left+88,top+63,"MORNING LIGHT",fg,1);
    text(left+88,top+88,"COSMOS MUSIC",muted,1);
    roundrect(left+18,top+130,col-36,5,light_mode?0xFFC8D1E0:0xFF55516F);
    roundrect(left+18,top+130,(col-36)/2,5,0xFF9B8CFF);
    aa_circle(left+col/2,top+132,7,0xFFF2F1FF);
    text(left+24,top+158,"PREVIOUS      PLAY      NEXT",muted,1);
    text(left+18,top+cardh-30,"VOLUME  ----------------",muted,1);

    int wx=left+col+gap;
    tablet_panel(wx,top,col,cardh,panel);
    text(wx+18,top+18,"WEATHER",fg,1);
    aa_circle(wx+62,top+94,26,0xFFFFD477);
    aa_circle(wx+91,top+105,18,light_mode?0xFFE8EDF5:0xFF34334F);
    text(wx+112,top+72,"68 F",fg,3);
    text(wx+112,top+118,"PARTLY CLOUDY",muted,1);
    rect(wx+18,top+158,col-36,1,light_mode?0xFFC8D1E0:0xFF55516F);
    text(wx+18,top+178,"TODAY     HIGH 72  /  LOW 51",muted,1);
    text(wx+18,top+cardh-30,"RAIN CHANCE  10%",muted,1);

    int tx=left+2*(col+gap);
    int taskw=right-tx;
    if(taskw<160)taskw=col;
    tablet_panel(tx,top,taskw,cardh,panel);
    text(tx+18,top+18,"TODAY'S FLOW",fg,1);
    const char *tasks[3]={"11:00  DESIGN WALKTHROUGH","12:30  LUNCH BREAK","2:00   REVIEW DRAFTS"};
    for(int i=0;i<3;i++){
        int yy=top+54+i*48;
        roundrect(tx+14,yy,taskw-28,38,inner);
        aa_circle(tx+30,yy+19,7,0xFF9B8CFF);
        text(tx+46,yy+14,tasks[i],fg,1);
    }
    roundrect(tx+14,top+cardh-42,taskw-28,30,inner);
    text(tx+28,top+cardh-33,"+  ADD TASK",muted,1);

    /* Notebook/project workspace and connected-device panel. */
    int workw=(mainw*2)/3-gap/2;
    int sharex=left+workw+gap;
    int sharew=right-sharex;
    if(sharew<150){sharew=mainw-workw-gap;workw=mainw-sharew-gap;}
    tablet_panel(left,lower,workw,lowerh,panel);
    text(left+18,lower+18,"NOTEBOOK  /  PROJECTS",fg,1);
    text(left+20,lower+62,"IDEAS",muted,1);
    text(left+20,lower+96,"TRIP PLAN",muted,1);
    text(left+20,lower+130,"GROCERY",muted,1);
    rect(left+workw/3,lower+48,1,lowerh-66,light_mode?0xFFC8D1E0:0xFF55516F);
    text(left+workw/3+18,lower+62,"WELCOME TO YOUR WORKSPACE",fg,1);
    text(left+workw/3+18,lower+104,"Your projects and notes will appear here.",muted,1);
    text(left+workw/3+18,lower+138,"Create a note or open a project to get started.",muted,1);

    tablet_panel(sharex,lower,sharew,lowerh,panel);
    text(sharex+16,lower+18,"QUICK SHARE",fg,1);
    roundrect(sharex+12,lower+54,sharew-24,48,inner);
    text(sharex+24,lower+70,"HEADPHONES  CONNECTED",fg,1);
    roundrect(sharex+12,lower+112,sharew-24,48,inner);
    text(sharex+24,lower+128,"HOME DEVICES",fg,1);
    text(sharex+16,lower+178,"NEARBY DEVICES",muted,1);
    text(sharex+16,lower+210,"No other devices connected",muted,1);
}
#endif
