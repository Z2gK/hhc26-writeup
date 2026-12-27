typedef unsigned char   undefined;

typedef unsigned char    byte;
typedef unsigned char    dwfenc;
typedef unsigned int    dword;
typedef unsigned long    qword;
typedef unsigned char    uchar;
typedef unsigned int    uint;
typedef unsigned long    ulong;
typedef unsigned char    undefined1;
typedef unsigned short    undefined2;
typedef unsigned int    undefined4;
typedef unsigned long    undefined8;
typedef unsigned short    ushort;
typedef unsigned short    word;
typedef struct eh_frame_hdr eh_frame_hdr, *Peh_frame_hdr;

struct eh_frame_hdr {
    byte eh_frame_hdr_version; // Exception Handler Frame Header Version
    dwfenc eh_frame_pointer_encoding; // Exception Handler Frame Pointer Encoding
    dwfenc eh_frame_desc_entry_count_encoding; // Encoding of # of Exception Handler FDEs
    dwfenc eh_frame_table_encoding; // Exception Handler Table Encoding
};

typedef struct NoteGnuPropertyElement_4 NoteGnuPropertyElement_4, *PNoteGnuPropertyElement_4;

struct NoteGnuPropertyElement_4 {
    dword prType;
    dword prDatasz;
    byte data[4];
};

typedef struct fde_table_entry fde_table_entry, *Pfde_table_entry;

struct fde_table_entry {
    dword initial_loc; // Initial Location
    dword data_loc; // Data location
};

typedef void _IO_lock_t;

typedef struct _IO_marker _IO_marker, *P_IO_marker;

typedef struct _IO_FILE _IO_FILE, *P_IO_FILE;

typedef long __off_t;

typedef long __off64_t;

typedef ulong size_t;

struct _IO_FILE {
    int _flags;
    char *_IO_read_ptr;
    char *_IO_read_end;
    char *_IO_read_base;
    char *_IO_write_base;
    char *_IO_write_ptr;
    char *_IO_write_end;
    char *_IO_buf_base;
    char *_IO_buf_end;
    char *_IO_save_base;
    char *_IO_backup_base;
    char *_IO_save_end;
    struct _IO_marker *_markers;
    struct _IO_FILE *_chain;
    int _fileno;
    int _flags2;
    __off_t _old_offset;
    ushort _cur_column;
    char _vtable_offset;
    char _shortbuf[1];
    _IO_lock_t *_lock;
    __off64_t _offset;
    void *__pad1;
    void *__pad2;
    void *__pad3;
    void *__pad4;
    size_t __pad5;
    int _mode;
    char _unused2[20];
};

struct _IO_marker {
    struct _IO_marker *_next;
    struct _IO_FILE *_sbuf;
    int _pos;
};

typedef struct asn1_object_st asn1_object_st, *Pasn1_object_st;

typedef struct asn1_object_st ASN1_OBJECT;

struct asn1_object_st {
    char *sn;
    char **ln;
    int nid;
    int length;
    uchar *data;
    int flags;
};

typedef struct ASN1_VALUE_st ASN1_VALUE_st, *PASN1_VALUE_st;

struct ASN1_VALUE_st {
};

typedef struct ASN1_VALUE_st ASN1_VALUE;

typedef struct asn1_type_st asn1_type_st, *Pasn1_type_st;

typedef struct asn1_type_st ASN1_TYPE;

typedef union _union_257 _union_257, *P_union_257;

typedef int ASN1_BOOLEAN;

typedef struct asn1_string_st asn1_string_st, *Pasn1_string_st;

typedef struct asn1_string_st ASN1_STRING;

typedef struct asn1_string_st ASN1_INTEGER;

typedef struct asn1_string_st ASN1_ENUMERATED;

typedef struct asn1_string_st ASN1_BIT_STRING;

typedef struct asn1_string_st ASN1_OCTET_STRING;

typedef struct asn1_string_st ASN1_PRINTABLESTRING;

typedef struct asn1_string_st ASN1_T61STRING;

typedef struct asn1_string_st ASN1_IA5STRING;

typedef struct asn1_string_st ASN1_GENERALSTRING;

typedef struct asn1_string_st ASN1_BMPSTRING;

typedef struct asn1_string_st ASN1_UNIVERSALSTRING;

typedef struct asn1_string_st ASN1_UTCTIME;

typedef struct asn1_string_st ASN1_GENERALIZEDTIME;

typedef struct asn1_string_st ASN1_VISIBLESTRING;

typedef struct asn1_string_st ASN1_UTF8STRING;

union _union_257 {
    char *ptr;
    ASN1_BOOLEAN boolean;
    ASN1_STRING *asn1_string;
    ASN1_OBJECT *object;
    ASN1_INTEGER *integer;
    ASN1_ENUMERATED *enumerated;
    ASN1_BIT_STRING *bit_string;
    ASN1_OCTET_STRING *octet_string;
    ASN1_PRINTABLESTRING *printablestring;
    ASN1_T61STRING *t61string;
    ASN1_IA5STRING *ia5string;
    ASN1_GENERALSTRING *generalstring;
    ASN1_BMPSTRING *bmpstring;
    ASN1_UNIVERSALSTRING *universalstring;
    ASN1_UTCTIME *utctime;
    ASN1_GENERALIZEDTIME *generalizedtime;
    ASN1_VISIBLESTRING *visiblestring;
    ASN1_UTF8STRING *utf8string;
    ASN1_STRING *set;
    ASN1_STRING *sequence;
    ASN1_VALUE *asn1_value;
};

struct asn1_type_st {
    int type;
    union _union_257 value;
};

struct asn1_string_st {
    int length;
    int type;
    uchar *data;
    long flags;
};

typedef struct _IO_FILE FILE;

typedef struct evp_cipher_ctx_st evp_cipher_ctx_st, *Pevp_cipher_ctx_st;

typedef struct evp_cipher_ctx_st EVP_CIPHER_CTX;

typedef struct evp_cipher_st evp_cipher_st, *Pevp_cipher_st;

typedef struct evp_cipher_st EVP_CIPHER;

typedef struct engine_st engine_st, *Pengine_st;

typedef struct engine_st ENGINE;

struct engine_st {
};

struct evp_cipher_ctx_st {
    EVP_CIPHER *cipher;
    ENGINE *engine;
    int encrypt;
    int buf_len;
    uchar oiv[16];
    uchar iv[16];
    uchar buf[32];
    int num;
    void *app_data;
    int key_len;
    ulong flags;
    void *cipher_data;
    int final_used;
    int block_mask;
    uchar final[32];
};

struct evp_cipher_st {
    int nid;
    int block_size;
    int key_len;
    int iv_len;
    ulong flags;
    int (*init)(EVP_CIPHER_CTX *, uchar *, uchar *, int);
    int (*do_cipher)(EVP_CIPHER_CTX *, uchar *, uchar *, size_t);
    int (*cleanup)(EVP_CIPHER_CTX *);
    int ctx_size;
    int (*set_asn1_parameters)(EVP_CIPHER_CTX *, ASN1_TYPE *);
    int (*get_asn1_parameters)(EVP_CIPHER_CTX *, ASN1_TYPE *);
    int (*ctrl)(EVP_CIPHER_CTX *, int, int, void *);
    void *app_data;
};

typedef enum Elf_ProgramHeaderType {
    PT_NULL=0,
    PT_LOAD=1,
    PT_DYNAMIC=2,
    PT_INTERP=3,
    PT_NOTE=4,
    PT_SHLIB=5,
    PT_PHDR=6,
    PT_TLS=7,
    PT_GNU_EH_FRAME=1685382480,
    PT_GNU_STACK=1685382481,
    PT_GNU_RELRO=1685382482
} Elf_ProgramHeaderType;

typedef struct Elf64_Shdr Elf64_Shdr, *PElf64_Shdr;

typedef enum Elf_SectionHeaderType {
    SHT_NULL=0,
    SHT_PROGBITS=1,
    SHT_SYMTAB=2,
    SHT_STRTAB=3,
    SHT_RELA=4,
    SHT_HASH=5,
    SHT_DYNAMIC=6,
    SHT_NOTE=7,
    SHT_NOBITS=8,
    SHT_REL=9,
    SHT_SHLIB=10,
    SHT_DYNSYM=11,
    SHT_INIT_ARRAY=14,
    SHT_FINI_ARRAY=15,
    SHT_PREINIT_ARRAY=16,
    SHT_GROUP=17,
    SHT_SYMTAB_SHNDX=18,
    SHT_ANDROID_REL=1610612737,
    SHT_ANDROID_RELA=1610612738,
    SHT_GNU_ATTRIBUTES=1879048181,
    SHT_GNU_HASH=1879048182,
    SHT_GNU_LIBLIST=1879048183,
    SHT_CHECKSUM=1879048184,
    SHT_SUNW_move=1879048186,
    SHT_SUNW_COMDAT=1879048187,
    SHT_SUNW_syminfo=1879048188,
    SHT_GNU_verdef=1879048189,
    SHT_GNU_verneed=1879048190,
    SHT_GNU_versym=1879048191
} Elf_SectionHeaderType;

struct Elf64_Shdr {
    dword sh_name;
    enum Elf_SectionHeaderType sh_type;
    qword sh_flags;
    qword sh_addr;
    qword sh_offset;
    qword sh_size;
    dword sh_link;
    dword sh_info;
    qword sh_addralign;
    qword sh_entsize;
};

typedef struct Elf64_Dyn Elf64_Dyn, *PElf64_Dyn;

typedef enum Elf64_DynTag {
    DT_NULL=0,
    DT_NEEDED=1,
    DT_PLTRELSZ=2,
    DT_PLTGOT=3,
    DT_HASH=4,
    DT_STRTAB=5,
    DT_SYMTAB=6,
    DT_RELA=7,
    DT_RELASZ=8,
    DT_RELAENT=9,
    DT_STRSZ=10,
    DT_SYMENT=11,
    DT_INIT=12,
    DT_FINI=13,
    DT_SONAME=14,
    DT_RPATH=15,
    DT_SYMBOLIC=16,
    DT_REL=17,
    DT_RELSZ=18,
    DT_RELENT=19,
    DT_PLTREL=20,
    DT_DEBUG=21,
    DT_TEXTREL=22,
    DT_JMPREL=23,
    DT_BIND_NOW=24,
    DT_INIT_ARRAY=25,
    DT_FINI_ARRAY=26,
    DT_INIT_ARRAYSZ=27,
    DT_FINI_ARRAYSZ=28,
    DT_RUNPATH=29,
    DT_FLAGS=30,
    DT_PREINIT_ARRAY=32,
    DT_PREINIT_ARRAYSZ=33,
    DT_RELRSZ=35,
    DT_RELR=36,
    DT_RELRENT=37,
    DT_ANDROID_REL=1610612751,
    DT_ANDROID_RELSZ=1610612752,
    DT_ANDROID_RELA=1610612753,
    DT_ANDROID_RELASZ=1610612754,
    DT_ANDROID_RELR=1879040000,
    DT_ANDROID_RELRSZ=1879040001,
    DT_ANDROID_RELRENT=1879040003,
    DT_GNU_PRELINKED=1879047669,
    DT_GNU_CONFLICTSZ=1879047670,
    DT_GNU_LIBLISTSZ=1879047671,
    DT_CHECKSUM=1879047672,
    DT_PLTPADSZ=1879047673,
    DT_MOVEENT=1879047674,
    DT_MOVESZ=1879047675,
    DT_FEATURE_1=1879047676,
    DT_POSFLAG_1=1879047677,
    DT_SYMINSZ=1879047678,
    DT_SYMINENT=1879047679,
    DT_GNU_XHASH=1879047924,
    DT_GNU_HASH=1879047925,
    DT_TLSDESC_PLT=1879047926,
    DT_TLSDESC_GOT=1879047927,
    DT_GNU_CONFLICT=1879047928,
    DT_GNU_LIBLIST=1879047929,
    DT_CONFIG=1879047930,
    DT_DEPAUDIT=1879047931,
    DT_AUDIT=1879047932,
    DT_PLTPAD=1879047933,
    DT_MOVETAB=1879047934,
    DT_SYMINFO=1879047935,
    DT_VERSYM=1879048176,
    DT_RELACOUNT=1879048185,
    DT_RELCOUNT=1879048186,
    DT_FLAGS_1=1879048187,
    DT_VERDEF=1879048188,
    DT_VERDEFNUM=1879048189,
    DT_VERNEED=1879048190,
    DT_VERNEEDNUM=1879048191,
    DT_AUXILIARY=2147483645,
    DT_FILTER=2147483647
} Elf64_DynTag;

struct Elf64_Dyn {
    enum Elf64_DynTag d_tag;
    qword d_val;
};

typedef struct GnuBuildId GnuBuildId, *PGnuBuildId;

struct GnuBuildId {
    dword namesz; // Length of name field
    dword descsz; // Length of description field
    dword type; // Vendor specific type
    char name[4]; // Vendor name
    byte hash[20];
};

typedef struct Elf64_Sym Elf64_Sym, *PElf64_Sym;

struct Elf64_Sym {
    dword st_name;
    byte st_info;
    byte st_other;
    word st_shndx;
    qword st_value;
    qword st_size;
};

typedef struct NoteGnuProperty_4 NoteGnuProperty_4, *PNoteGnuProperty_4;

struct NoteGnuProperty_4 {
    dword namesz; // Length of name field
    dword descsz; // Length of description field
    dword type; // Vendor specific type
    char name[4]; // Vendor name
};

typedef struct Elf64_Rela Elf64_Rela, *PElf64_Rela;

struct Elf64_Rela {
    qword r_offset; // location to apply the relocation action
    qword r_info; // the symbol table index and the type of relocation
    qword r_addend; // a constant addend used to compute the relocatable field value
};

typedef struct Elf64_Ehdr Elf64_Ehdr, *PElf64_Ehdr;

struct Elf64_Ehdr {
    byte e_ident_magic_num;
    char e_ident_magic_str[3];
    byte e_ident_class;
    byte e_ident_data;
    byte e_ident_version;
    byte e_ident_osabi;
    byte e_ident_abiversion;
    byte e_ident_pad[7];
    word e_type;
    word e_machine;
    dword e_version;
    qword e_entry;
    qword e_phoff;
    qword e_shoff;
    dword e_flags;
    word e_ehsize;
    word e_phentsize;
    word e_phnum;
    word e_shentsize;
    word e_shnum;
    word e_shstrndx;
};

typedef struct Elf64_Phdr Elf64_Phdr, *PElf64_Phdr;

struct Elf64_Phdr {
    enum Elf_ProgramHeaderType p_type;
    dword p_flags;
    qword p_offset;
    qword p_vaddr;
    qword p_paddr;
    qword p_filesz;
    qword p_memsz;
    qword p_align;
};

typedef struct NoteAbiTag NoteAbiTag, *PNoteAbiTag;

struct NoteAbiTag {
    dword namesz; // Length of name field
    dword descsz; // Length of description field
    dword type; // Vendor specific type
    char name[4]; // Vendor name
    dword abiType; // 0 == Linux
    dword requiredKernelVersion[3]; // Major.minor.patch
};



undefined FUN_001011d0;
char DAT_001040e0;
undefined *PTR_LOOP_001040d0;
undefined8 stdout;

void _DT_INIT(void)

{
  __gmon_start__();
  return;
}



void FUN_00101020(void)

{
  (*(code *)(undefined *)0x0)();
  return;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

int printf(char *__format,...)

{
  int iVar1;
  
  iVar1 = printf(__format);
  return iVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

int snprintf(char *__s,size_t __maxlen,char *__format,...)

{
  int iVar1;
  
  iVar1 = snprintf(__s,__maxlen,__format);
  return iVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

char * stpcpy(char *__dest,char *__src)

{
  char *pcVar1;
  
  pcVar1 = stpcpy(__dest,__src);
  return pcVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

int puts(char *__s)

{
  int iVar1;
  
  iVar1 = puts(__s);
  return iVar1;
}



void __isoc99_sscanf(void)

{
  __isoc99_sscanf();
  return;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

void exit(int __status)

{
                    // WARNING: Subroutine does not return
  exit(__status);
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

FILE * fopen(char *__filename,char *__modes)

{
  FILE *pFVar1;
  
  pFVar1 = fopen(__filename,__modes);
  return pFVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

int unlink(char *__name)

{
  int iVar1;
  
  iVar1 = unlink(__name);
  return iVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

uchar * SHA256(uchar *d,size_t n,uchar *md)

{
  uchar *puVar1;
  
  puVar1 = SHA256(d,n,md);
  return puVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

char * fgets(char *__s,int __n,FILE *__stream)

{
  char *pcVar1;
  
  pcVar1 = fgets(__s,__n,__stream);
  return pcVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

size_t strlen(char *__s)

{
  size_t sVar1;
  
  sVar1 = strlen(__s);
  return sVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

int sprintf(char *__s,char *__format,...)

{
  int iVar1;
  
  iVar1 = sprintf(__s,__format);
  return iVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

uint sleep(uint __seconds)

{
  uint uVar1;
  
  uVar1 = sleep(__seconds);
  return uVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

int EVP_DecryptUpdate(EVP_CIPHER_CTX *ctx,uchar *out,int *outl,uchar *in,int inl)

{
  int iVar1;
  
  iVar1 = EVP_DecryptUpdate(ctx,out,outl,in,inl);
  return iVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

size_t fread(void *__ptr,size_t __size,size_t __n,FILE *__stream)

{
  size_t sVar1;
  
  sVar1 = fread(__ptr,__size,__n,__stream);
  return sVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

void EVP_CIPHER_CTX_free(EVP_CIPHER_CTX *a)

{
  EVP_CIPHER_CTX_free(a);
  return;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

int strcmp(char *__s1,char *__s2)

{
  int iVar1;
  
  iVar1 = strcmp(__s1,__s2);
  return iVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

char * strcpy(char *__dest,char *__src)

{
  char *pcVar1;
  
  pcVar1 = strcpy(__dest,__src);
  return pcVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

int EVP_DecryptInit_ex(EVP_CIPHER_CTX *ctx,EVP_CIPHER *cipher,ENGINE *impl,uchar *key,uchar *iv)

{
  int iVar1;
  
  iVar1 = EVP_DecryptInit_ex(ctx,cipher,impl,key,iv);
  return iVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

EVP_CIPHER * EVP_aes_256_cbc(void)

{
  EVP_CIPHER *pEVar1;
  
  pEVar1 = EVP_aes_256_cbc();
  return pEVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

EVP_CIPHER_CTX * EVP_CIPHER_CTX_new(void)

{
  EVP_CIPHER_CTX *pEVar1;
  
  pEVar1 = EVP_CIPHER_CTX_new();
  return pEVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

int fclose(FILE *__stream)

{
  int iVar1;
  
  iVar1 = fclose(__stream);
  return iVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

size_t fwrite(void *__ptr,size_t __size,size_t __n,FILE *__s)

{
  size_t sVar1;
  
  sVar1 = fwrite(__ptr,__size,__n,__s);
  return sVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

int fprintf(FILE *__stream,char *__format,...)

{
  int iVar1;
  
  iVar1 = fprintf(__stream,__format);
  return iVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

int EVP_DecryptFinal_ex(EVP_CIPHER_CTX *ctx,uchar *outm,int *outl)

{
  int iVar1;
  
  iVar1 = EVP_DecryptFinal_ex(ctx,outm,outl);
  return iVar1;
}



void __cxa_finalize(void)

{
  __cxa_finalize();
  return;
}



undefined8 FUN_001011d0(int param_1,undefined8 *param_2)

{
  char *__s1;
  int iVar1;
  undefined8 uVar2;
  undefined1 local_a8 [16];
  char local_98 [136];
  
  puts("=== Santa Secure Decryptor ===");
  if (param_1 == 2) {
    __s1 = (char *)param_2[1];
    iVar1 = strcmp(__s1,"file1.enc");
    if (iVar1 != 0) {
      iVar1 = strcmp(__s1,"file2.enc");
      if (iVar1 != 0) {
        iVar1 = strcmp(__s1,"file3.enc");
        if (iVar1 != 0) {
          iVar1 = strcmp(__s1,"file4.enc");
          if (iVar1 != 0) {
            puts("Unknown file.");
            goto LAB_00101292;
          }
        }
      }
    }
    puts("Decrypting...");
    local_a8[0] = 0;
    snprintf(local_98,0x80,"%s%s",local_a8,__s1);
    FUN_00101730(local_98);
    puts("\nDone.");
    uVar2 = 0;
  }
  else {
    printf("Usage: %s <file1.enc|file2.enc|file3.enc|file4.enc>\n",*param_2);
LAB_00101292:
    uVar2 = 1;
  }
  return uVar2;
}



void processEntry entry(undefined8 param_1,undefined8 param_2)

{
  undefined1 auStack_8 [8];
  
  __libc_start_main(FUN_001011d0,param_2,&stack0x00000008,0,0,param_1,auStack_8);
  do {
                    // WARNING: Do nothing block with infinite loop
  } while( true );
}



// WARNING: Removing unreachable block (ram,0x00101303)
// WARNING: Removing unreachable block (ram,0x0010130f)

void FUN_001012f0(void)

{
  return;
}



// WARNING: Removing unreachable block (ram,0x00101344)
// WARNING: Removing unreachable block (ram,0x00101350)

void FUN_00101320(void)

{
  return;
}



void _FINI_0(void)

{
  if (DAT_001040e0 != '\0') {
    return;
  }
  __cxa_finalize(PTR_LOOP_001040d0);
  FUN_001012f0();
  DAT_001040e0 = 1;
  return;
}



void _INIT_0(void)

{
  FUN_00101320();
  return;
}



void FUN_001013b0(byte *param_1,int param_2,byte param_3)

{
  byte *pbVar1;
  
  if (0 < param_2) {
    pbVar1 = param_1 + param_2;
    do {
      *param_1 = *param_1 ^ param_3;
      param_1 = param_1 + 1;
    } while (param_1 != pbVar1);
  }
  return;
}



void FUN_001013d0(char *param_1)

{
  char local_18 [24];
  
  builtin_strncpy(local_18,"meta.txt",9);
  strcpy(param_1,local_18);
  return;
}



void FUN_00101400(undefined1 *param_1)

{
  *param_1 = 0;
  return;
}



void FUN_00101410(char *param_1)

{
  byte *pbVar1;
  byte local_12 [18];
  
  local_12[0] = 0x70;
  local_12[1] = 0x62;
  local_12[2] = 0x6d;
  local_12[3] = 0x77;
  local_12[4] = 0x62;
  local_12[5] = 0x5c;
  local_12[6] = 0x68;
  local_12[7] = 0x66;
  local_12[8] = 0x7a;
  local_12[9] = 0;
  pbVar1 = local_12;
  do {
    *pbVar1 = *pbVar1 ^ 3;
    pbVar1 = pbVar1 + 1;
  } while (pbVar1 != local_12 + 9);
  strcpy(param_1,(char *)local_12);
  return;
}



void FUN_00101460(uchar *param_1,char *param_2)

{
  byte bVar1;
  size_t n;
  byte *pbVar2;
  char *__s;
  byte local_48 [32];
  
  pbVar2 = local_48;
  n = strlen((char *)param_1);
  SHA256(param_1,n,local_48);
  __s = param_2;
  do {
    bVar1 = *pbVar2;
    pbVar2 = pbVar2 + 1;
    sprintf(__s,"%02x",(ulong)bVar1);
    __s = __s + 2;
  } while (pbVar2 != &stack0xffffffffffffffd8);
  param_2[0x40] = '\0';
  return;
}



void FUN_001014d0(undefined8 *param_1,uchar *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  uint uVar8;
  byte *pbVar9;
  char *pcVar10;
  ulong uVar11;
  char *pcVar12;
  ulong uVar13;
  long lVar15;
  char local_e8 [64];
  undefined8 local_a8;
  undefined2 local_a0;
  undefined8 auStack_98 [15];
  ulong uVar14;
  
  pcVar12 = local_e8;
  local_a8 = 0x66685c62776d6270;
  local_a0 = 0x7a;
  pbVar9 = (byte *)&local_a8;
  do {
    *pbVar9 = *pbVar9 ^ 3;
    pbVar9 = pbVar9 + 1;
  } while (pbVar9 != (byte *)((long)&local_a0 + 1));
  pcVar10 = stpcpy(local_e8,(char *)&local_a8);
  uVar11 = (long)pcVar10 - (long)local_e8;
  pbVar9 = (byte *)&local_a8;
  if (7 < (uint)uVar11) {
    uVar13 = 0;
    do {
      uVar8 = (int)uVar13 + 8;
      uVar14 = (ulong)uVar8;
      *(undefined8 *)((long)&local_a8 + uVar13) = *(undefined8 *)(local_e8 + uVar13);
      uVar13 = uVar14;
    } while (uVar8 < ((uint)uVar11 & 0xfffffff8));
    pbVar9 = (byte *)((long)&local_a8 + uVar14);
    pcVar12 = local_e8 + uVar14;
  }
  lVar15 = 0;
  if ((uVar11 & 4) != 0) {
    *(undefined4 *)pbVar9 = *(undefined4 *)pcVar12;
    lVar15 = 4;
  }
  if ((uVar11 & 2) != 0) {
    *(undefined2 *)(pbVar9 + lVar15) = *(undefined2 *)(pcVar12 + lVar15);
    lVar15 = lVar15 + 2;
  }
  if ((uVar11 & 1) != 0) {
    pbVar9[lVar15] = pcVar12[lVar15];
  }
  uVar1 = param_1[1];
  uVar2 = param_1[2];
  uVar3 = param_1[3];
  uVar4 = param_1[4];
  uVar5 = param_1[5];
  uVar6 = param_1[6];
  uVar7 = param_1[7];
  *(undefined8 *)((long)&local_a8 + uVar11) = *param_1;
  *(undefined8 *)((long)&local_a0 + uVar11) = uVar1;
  *(undefined8 *)((long)auStack_98 + uVar11) = uVar2;
  *(undefined8 *)((long)auStack_98 + uVar11 + 8) = uVar3;
  *(undefined8 *)((long)auStack_98 + uVar11 + 0x10) = uVar4;
  *(undefined8 *)((long)auStack_98 + uVar11 + 0x18) = uVar5;
  *(undefined8 *)((long)auStack_98 + uVar11 + 0x20) = uVar6;
  *(undefined8 *)((long)auStack_98 + uVar11 + 0x28) = uVar7;
  SHA256((uchar *)&local_a8,uVar11 + 0x40,param_2);
  return;
}



void FUN_00101610(char *param_1,undefined8 param_2)

{
  int iVar1;
  FILE *__stream;
  EVP_CIPHER_CTX *ctx;
  EVP_CIPHER *cipher;
  size_t sVar2;
  int local_86c;
  undefined1 local_868 [16];
  uchar local_858 [32];
  uchar local_838 [1024];
  uchar local_438 [1040];
  
  __stream = fopen(param_1,"rb");
  if (__stream != (FILE *)0x0) {
    local_868 = (undefined1  [16])0x0;
    FUN_001014d0(param_2,local_858);
    ctx = EVP_CIPHER_CTX_new();
    cipher = EVP_aes_256_cbc();
    EVP_DecryptInit_ex(ctx,cipher,(ENGINE *)0x0,local_858,local_868);
    while( true ) {
      sVar2 = fread(local_838,1,0x400,__stream);
      if ((int)sVar2 < 1) break;
      EVP_DecryptUpdate(ctx,local_438,&local_86c,local_838,(int)sVar2);
      fwrite(local_438,1,(long)local_86c,stdout);
    }
    iVar1 = EVP_DecryptFinal_ex(ctx,local_438,&local_86c);
    if (iVar1 != 0) {
      fwrite(local_438,1,(long)local_86c,stdout);
    }
    EVP_CIPHER_CTX_free(ctx);
    fclose(__stream);
  }
  return;
}



void FUN_00101730(undefined8 param_1)

{
  FILE *pFVar1;
  char acStack_368 [32];
  undefined1 local_348 [80];
  undefined1 local_2f8 [16];
  undefined1 local_2e8 [16];
  undefined1 local_2d8 [16];
  undefined1 local_2c8 [16];
  undefined1 local_2b8;
  undefined1 local_2a8 [16];
  undefined1 local_298 [16];
  undefined1 local_288 [16];
  undefined1 local_278 [16];
  undefined1 local_268 [16];
  undefined1 local_258 [16];
  undefined1 local_248 [16];
  undefined1 local_238 [16];
  undefined1 local_228 [16];
  undefined1 local_218 [16];
  undefined1 local_208 [16];
  undefined1 local_1f8 [16];
  undefined1 local_1e8 [16];
  undefined1 local_1d8 [16];
  undefined1 local_1c8 [16];
  undefined1 local_1b8 [16];
  undefined1 local_1a8 [16];
  undefined1 local_198 [16];
  undefined1 local_188 [16];
  undefined1 local_178 [16];
  undefined1 local_168 [16];
  undefined1 local_158 [16];
  undefined1 local_148 [16];
  undefined1 local_138 [16];
  undefined1 local_128 [16];
  undefined1 local_118 [16];
  undefined1 local_108 [16];
  undefined1 local_f8 [16];
  undefined1 local_e8 [16];
  undefined1 local_d8 [16];
  undefined1 local_c8 [16];
  undefined1 local_b8 [16];
  undefined1 local_a8 [16];
  undefined1 local_98 [16];
  undefined1 local_88 [16];
  undefined1 local_78 [16];
  undefined1 local_68 [16];
  undefined1 local_58 [16];
  undefined1 local_48 [16];
  undefined1 local_38 [16];
  
  local_128[8] = 0;
  local_128._0_8_ = 0x7478742e6174656d;
  strcpy(acStack_368,local_128);
  FUN_00101460(param_1,local_348);
  pFVar1 = fopen(acStack_368,"w");
  if (pFVar1 != (FILE *)0x0) {
    fprintf(pFVar1,"file=%s\n",param_1);
    fprintf(pFVar1,"hash=%s\n",local_348);
    fclose(pFVar1);
    sleep(3);
    local_228 = (undefined1  [16])0x0;
    local_218 = (undefined1  [16])0x0;
    local_208 = (undefined1  [16])0x0;
    local_1f8 = (undefined1  [16])0x0;
    local_1e8 = (undefined1  [16])0x0;
    local_1d8 = (undefined1  [16])0x0;
    local_1c8 = (undefined1  [16])0x0;
    local_1b8 = (undefined1  [16])0x0;
    local_1a8 = (undefined1  [16])0x0;
    local_198 = (undefined1  [16])0x0;
    local_188 = (undefined1  [16])0x0;
    local_178 = (undefined1  [16])0x0;
    local_168 = (undefined1  [16])0x0;
    local_158 = (undefined1  [16])0x0;
    local_148 = (undefined1  [16])0x0;
    local_138 = (undefined1  [16])0x0;
    local_128 = (undefined1  [16])0x0;
    local_118 = (undefined1  [16])0x0;
    local_108 = (undefined1  [16])0x0;
    local_f8 = (undefined1  [16])0x0;
    local_e8 = (undefined1  [16])0x0;
    local_d8 = (undefined1  [16])0x0;
    local_c8 = (undefined1  [16])0x0;
    local_b8 = (undefined1  [16])0x0;
    local_a8 = (undefined1  [16])0x0;
    local_98 = (undefined1  [16])0x0;
    local_88 = (undefined1  [16])0x0;
    local_78 = (undefined1  [16])0x0;
    local_68 = (undefined1  [16])0x0;
    local_58 = (undefined1  [16])0x0;
    local_48 = (undefined1  [16])0x0;
    local_38 = (undefined1  [16])0x0;
    pFVar1 = fopen(acStack_368,"r");
    if (pFVar1 != (FILE *)0x0) {
      fgets(local_228,0x100,pFVar1);
      fgets(local_128,0x100,pFVar1);
      fclose(pFVar1);
      unlink(acStack_368);
      local_2a8 = (undefined1  [16])0x0;
      local_298 = (undefined1  [16])0x0;
      local_288 = (undefined1  [16])0x0;
      local_278 = (undefined1  [16])0x0;
      local_268 = (undefined1  [16])0x0;
      local_258 = (undefined1  [16])0x0;
      local_248 = (undefined1  [16])0x0;
      local_238 = (undefined1  [16])0x0;
      local_2f8 = (undefined1  [16])0x0;
      local_2e8 = (undefined1  [16])0x0;
      local_2d8 = (undefined1  [16])0x0;
      local_2c8 = (undefined1  [16])0x0;
      local_2b8 = 0;
      __isoc99_sscanf(local_228,"file=%127s",local_2a8);
      __isoc99_sscanf(local_128,"hash=%64s",local_2f8);
      FUN_00101610(local_2a8,local_2f8);
      return;
    }
  }
                    // WARNING: Subroutine does not return
  exit(1);
}



void _DT_FINI(void)

{
  return;
}


