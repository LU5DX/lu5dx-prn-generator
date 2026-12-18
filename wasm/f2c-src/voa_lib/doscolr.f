c# DOScolr.for
      subroutine DOScolr    !  read DOS color table
      integer lenchar
      external lenchar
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
c jw      common /crun_directory/ rundir
c jw         character rundir*50
      COMMON /DOS_col/ncolors,index_DOS(20),colors(20),DOScol(20)
      character colors*6,DOScol*6
      character skip*1
C------------------------------------------------------------------
      nc=0
c jw      nch_run=lcount(rundir,50)
      open(17,file=rootdir(1:lenchar(rootdir))//sep//'database'//sep//'colors.dat',
     +     status='old',err=900)
      rewind(17)
      read(17,'(a)') skip    !  skip header card
10    read(17,11,end=100) colors(nc+1),index_DOS(nc+1),DOScol(nc+1)
11    format(a6,i5,2x,a6)
      nc=nc+1
      if(nc.lt.20) go to 10
100   close(17)
900   ncolors=nc
      return
      end


