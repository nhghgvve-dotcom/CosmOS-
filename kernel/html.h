#ifndef COSMOS_HTML_H
#define COSMOS_HTML_H
#include <stddef.h>
#include <stdint.h>

/* CosmOS HTML starter renderer.
   Deliberately bounded: text, headings, paragraphs, line breaks, and links.
   This is not a standards-complete HTML/CSS/JavaScript browser engine. */

#define COSMOS_HTML_MAX_TEXT 4096
#define COSMOS_HTML_MAX_NODES 96
#define COSMOS_HTML_LINE_WIDTH 72

typedef enum {
    COSMOS_HTML_TEXT,
    COSMOS_HTML_HEADING,
    COSMOS_HTML_PARAGRAPH,
    COSMOS_HTML_BREAK,
    COSMOS_HTML_LINK
} cosmos_html_kind;

typedef struct {
    cosmos_html_kind kind;
    char text[256];
} cosmos_html_node;

typedef struct {
    cosmos_html_node nodes[COSMOS_HTML_MAX_NODES];
    size_t count;
    char title[96];
} cosmos_html_document;

static int cosmos_html_name_eq(const char *a, size_t n, const char *b) {
    size_t i=0;
    while(b[i]) {
        char x=i<n?a[i]:0, y=b[i];
        if(x>='A'&&x<='Z')x=(char)(x+32);
        if(y>='A'&&y<='Z')y=(char)(y+32);
        if(x!=y)return 0;
        i++;
    }
    return i==n;
}
static void cosmos_html_trim_copy(char *out,size_t cap,const char *in,size_t n) {
    size_t a=0,b=n;
    while(a<b&&(in[a]==' '||in[a]=='\n'||in[a]=='\r'||in[a]=='\t'))a++;
    while(b>a&&(in[b-1]==' '||in[b-1]=='\n'||in[b-1]=='\r'||in[b-1]=='\t'))b--;
    size_t k=b-a;if(k>=cap)k=cap-1;
    for(size_t i=0;i<k;i++)out[i]=in[a+i];
    out[k]=0;
}
static int cosmos_html_add(cosmos_html_document *d,cosmos_html_kind kind,const char *s,size_t n) {
    if(d->count>=COSMOS_HTML_MAX_NODES)return 0;
    cosmos_html_node *node=&d->nodes[d->count++];
    node->kind=kind;
    cosmos_html_trim_copy(node->text,sizeof(node->text),s,n);
    return 1;
}
static int cosmos_html_parse(const char *src,size_t len,cosmos_html_document *out) {
    if(!src||!out)return 0;
    for(size_t i=0;i<sizeof(*out);i++)((uint8_t*)out)[i]=0;
    size_t i=0;
    while(i<len&&out->count<COSMOS_HTML_MAX_NODES) {
        if(src[i]=='<') {
            size_t end=i+1;while(end<len&&src[end]!='>')end++;
            if(end==len)break;
            size_t p=i+1;while(p<end&&(src[p]=='/'||src[p]==' '))p++;
            size_t q=p;while(q<end&&((src[q]>='a'&&src[q]<='z')||(src[q]>='A'&&src[q]<='Z')))q++;
            int closing=(i+1<len&&src[i+1]=='/');
            if(cosmos_html_name_eq(src+p,q-p,"title")&&!closing) {
                size_t t=end+1,u=t;
                while(u+7<len&&!(src[u]=='<'&&src[u+1]=='/'&&
                      (src[u+2]=='t'||src[u+2]=='T')&&
                      (src[u+3]=='i'||src[u+3]=='I')&&
                      (src[u+4]=='t'||src[u+4]=='T')&&
                      (src[u+5]=='l'||src[u+5]=='L')&&
                      (src[u+6]=='e'||src[u+6]=='E')))u++;
                cosmos_html_trim_copy(out->title,sizeof(out->title),src+t,u-t);
            } else if(!closing&&cosmos_html_name_eq(src+p,q-p,"br")) {
                cosmos_html_add(out,COSMOS_HTML_BREAK,"",0);
            } else if(!closing&&cosmos_html_name_eq(src+p,q-p,"h1")) {
                /* Heading style is applied to the following text node. */
                cosmos_html_add(out,COSMOS_HTML_HEADING,"",0);
            } else if(!closing&&cosmos_html_name_eq(src+p,q-p,"p")) {
                cosmos_html_add(out,COSMOS_HTML_PARAGRAPH,"",0);
            } else if(!closing&&cosmos_html_name_eq(src+p,q-p,"a")) {
                cosmos_html_add(out,COSMOS_HTML_LINK,"",0);
            } else if(closing&&
                (cosmos_html_name_eq(src+p,q-p,"p")||
                 cosmos_html_name_eq(src+p,q-p,"h1")||
                 cosmos_html_name_eq(src+p,q-p,"a"))) {
                cosmos_html_add(out,COSMOS_HTML_BREAK,"",0);
            }
            i=end+1;
        } else {
            size_t end=i;while(end<len&&src[end]!='<')end++;
            /* Decode the common safe HTML entities used in text. */
            char buf[256];size_t n=0;
            for(size_t k=i;k<end&&n+1<sizeof(buf);) {
                if(src[k]=='&') {
                    if(k+4<=end&&src[k+1]=='l'&&src[k+2]=='t'&&src[k+3]==';'){buf[n++]='<';k+=4;}
                    else if(k+4<=end&&src[k+1]=='g'&&src[k+2]=='t'&&src[k+3]==';'){buf[n++]='>';k+=4;}
                    else if(k+5<=end&&src[k+1]=='a'&&src[k+2]=='m'&&src[k+3]=='p'&&src[k+4]==';'){buf[n++]='&';k+=5;}
                    else {buf[n++]='&';k++;}
                } else buf[n++]=src[k++];
            }
            buf[n]=0;
            if(n)cosmos_html_add(out,COSMOS_HTML_TEXT,buf,n);
            i=end;
        }
    }
    return 1;
}
static void cosmos_html_render(const char *source,size_t length,int x,int y,int width,int height) {
    cosmos_html_document doc;
    if(!cosmos_html_parse(source,length,&doc))return;
    int cy=y;
    if(doc.title[0]) {
        text(x,cy,doc.title,0xFFCDBBFF,1);
        cy+=28;
    }
    for(size_t i=0;i<doc.count&&cy<y+height-18;i++) {
        cosmos_html_node *node=&doc.nodes[i];
        if(node->kind==COSMOS_HTML_BREAK){cy+=18;continue;}
        if(node->kind==COSMOS_HTML_PARAGRAPH){cy+=8;continue;}
        if(!node->text[0])continue;
        uint32_t color=node->kind==COSMOS_HTML_LINK?0xFF79D8F2:0xFFEDEAFF;
        int scale=node->kind==COSMOS_HTML_HEADING?2:1;
        int chars=width/(scale==2?16:8);if(chars<8)chars=8;
        size_t pos=0,n=0;while(node->text[n])n++;
        while(pos<n&&cy<y+height-18) {
            char line[256];size_t take=n-pos;
            if(take>(size_t)chars) {
                take=(size_t)chars;
                while(take>0&&node->text[pos+take]!=' ')take--;
                if(!take)take=(size_t)chars;
            }
            for(size_t k=0;k<take;k++)line[k]=node->text[pos+k];
            line[take]=0;
            text(x,cy,line,color,scale);
            cy+=scale==2?36:22;
            pos+=take;
            while(pos<n&&node->text[pos]==' ')pos++;
        }
    }
}
#endif
