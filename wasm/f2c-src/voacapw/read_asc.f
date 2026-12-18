      subroutine read_asc(model,*)       !  read common from modelW.ASC
c ---- converted from module voacapl_defs ----
      character*1 sep
      integer maxam
      character*16 voaver
      parameter (sep='/')
      parameter (maxam=25)
      parameter (voaver='Test')
c ---- converted from module crun_directory ----
      integer vpl
      parameter (vpl=128)
      character*128 rundir
      character*128 rootdir
      character*128 areadir
      character*128 areainv
      COMMON /crun_directory/rundir,rootdir,areadir,areainv
      character model*6

C
C Header file of ICEPAC.FOR
C to declare fields for data entry screens
C

      INTEGER*4 method
      CHARACTER*50 methodname
      INTEGER*4 icoeffs
      INTEGER*4 year
      REAL*8 montha(10)
      INTEGER*4 ssna(10)
      REAL*8 qindexa(10)
      INTEGER*4 ihr1
      INTEGER*4 ihr2
      INTEGER*4 ihrinc
      INTEGER*4 itimecode
      CHARACTER*10 tlatdeg,tlondeg
      CHARACTER*20 tname
      CHARACTER*10 rlatdeg,rlondeg
      CHARACTER*20 rname
      INTEGER*4 ipath
      REAL*4 gcdkm
      REAL*4 gcdnmi
      REAL*4 gcdmi
      REAL*4 TazR
      integer*4 freq(11)
      INTEGER*4 noise
      REAL*4 amind
      INTEGER*4 xlufp
      INTEGER*4 rsn
      REAL*4 pmp
      REAL*4 dmpx
      REAL*4 fprob(4)
      CHARACTER rec_dir*8,rec_file*12
      REAL*4 rec_bear,rec_gain

      COMMON /FIELDS/montha,qindexa,method,icoeffs,year,ssna,ihr1
     +     ,ihr2,ihrinc,itimecode,ipath,gcdkm,gcdnmi,gcdmi,TazR
     +     ,freq,noise,amind,xlufp,rsn,pmp,dmpx,fprob,rec_bear
     +     ,rec_gain,methodname,tlatdeg,tlondeg,tname,rlatdeg
     +     ,rlondeg,rname,rec_dir,rec_file

      INTEGER*4 numants,Index_ant
      INTEGER*4 minfreq
      INTEGER*4 maxfreq
      REAL*4 design_freq
      CHARACTER xmtr_dir*8,xmtr_file*12,xmtr_model*10
      REAL*4 beam_main
      REAL*4 TxPower

      COMMON /FIELDSa/numants,Index_ant,minfreq(4),maxfreq(4)
     +     ,design_freq(4),beam_main(4),TxPower(4),xmtr_dir(4)
     +     ,xmtr_file(4),xmtr_model(4)
C
C Header file of C:\SC3\ICE_SSN.FOR
C to declare fields for data entry screens
C

      REAL*8 flat(5)
      REAL*8 flon(5)
      INTEGER*4 utime(5)
      REAL*8 fof2(5)
      REAL*4 ssn_eff(5)
      REAL*4 ssn_ave

      COMMON /FIELD_SSN/flat,flon,fof2,utime,ssn_eff,ssn_ave
      COMMON /cbotlines/nbotlines,linesbot(14)
      COMMON /ctoplines/ntoplines,linestop( 7)
      COMMON /zMETHOD/kmeth
         integer*4 kmeth
c jw      common /crun_directory/ rundir
c jw         character rundir*50
c**********************************************************************

      nch_run=lcount(rundir,50)
      open(29,file=rundir(1:nch_run)//sep//model//'w.asc',
     +      status='old',err=999)
      rewind(29)
      i999=0

      read (29,1,err=900) method,methodname
1     format(i2,1x,a)
      read (29,2,err=900) icoeffs,year
2     format(11i6)
      read (29,3,err=900) montha
3     format(10f7.2)
      read (29,4,err=900) ssna
4     format(10i7)
      read (29,3,err=900) qindexa
      read (29,2,err=900) ihr1,ihr2,ihrinc,itimecode
      read (29,5,err=900) tlatdeg,tlondeg,tname
5     format(3a)
      read (29,5,err=900) rlatdeg,rlondeg,rname
      read (29,6,err=900) ipath,gcdkm,gcdnmi,gcdmi,TazR
6     format(i5,3f10.2,f10.4)
      read (29,2,err=900) freq
      read (29,7,err=900) noise,amind,xlufp,rsn,pmp,dmpx,fprob
7     format(i5,f10.6,2i5,2f10.4,4f10.5)
      read (29,8,err=900) rec_dir,rec_file,rec_bear,rec_gain
8     format(a,1x ,a,2f10.5)
      read (29,2,err=900) numants,Index_ant
      do 10 i=1,numants
       read (29,9,err=900) 
     +            minfreq(i),maxfreq(i),design_freq(i),xmtr_dir(i),
     +            xmtr_file(i),xmtr_model(i),beam_main(i),TxPower(i)
9     format(2i5,f10.5,1x,a,1x ,a,1x ,a,f10.5,f20.10)
10    continue
      read (29,11,err=900) nbotlines,linesbot
11    format(20i4)
      read (29,11,err=900) ntoplines,linestop
      read (29,12,err=900) flat
12    format(5f15.8)
      read (29,12,err=900) flon
      read (29,11,err=900) utime
      read (29,12,err=900) fof2
      read (29,12,err=900) ssn_eff
      read (29,12,err=900) ssn_ave
      read (29,1,err=900) kmeth
      read (29,2,err=900) i999

      close(29)
      if(i999.ne.999) go to 999
      return
900   close(29)
999   return 1      !  error return
      END
* -------------------------------------------------------------------- *


