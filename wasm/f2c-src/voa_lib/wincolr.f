c# WINcolr.for
      subroutine WINcolr    !  read DOS color table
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
      COMMON /WIN_col/ncolors,ncities_colors,ncontours_colors
     +     ,DOS_colors(20),colors(20),DOS_cities(7)
     +     ,cities_colors(7),DOS_contours(8),contours_colors(8)
         character DOS_colors*6,colors*10
         character DOS_cities*6,cities_colors*20
         character DOS_contours*6,contours_colors*20
      character skip*1
c jw      common /crun_directory/ rundir
c jw         character rundir*50
c jw      nch_run=lcount(rundir,50)

      open(17,file=rootdir(1:lenchar(rootdir))//sep//'database'//sep//'colors.win',
     +      status='old',err=900)
      rewind(17)
      read(17,'(a)') skip    !  skip header card
      read(17,*) ncolors,ncities_colors,ncontours_colors
      do 10 i=1,ncolors
10    read(17,11) DOS_colors(i),colors(i)
11    format(a6,1x,a)
      do 20 i=1,ncities_colors
20    read(17,11) DOS_cities(i),cities_colors(i)
      do 30 i=1,ncontours_colors
30    read(17,11) DOS_contours(i),contours_colors(i)
      close(17)
      return
900   write(*,'('' Could not OPEN file='',a,1h;)') 
     +     rootdir(1:lenchar(rootdir))//sep//'database'//sep//'colors.win'
      stop 'Missing file: colors.win'
      end


