      program foF2bin
      integer lenchar
      external lenchar
      dimension XF2COF(13,76,2)
      character coeff(2)*4,title*80
      character*128 filein, fileout
      character*128 working_dir
      integer iargc
      external iargc
      data coeff/'CCIR','URSI'/
      working_dir=''
      if (iargc() .eq. 1) then
         call getarg(1, working_dir)
         working_dir = working_dir(1:lenchar(working_dir))//'/'
      endif
      do 200 icoeff=1,2
      filein=working_dir(1:lenchar(working_dir))//'fof2'//coeff(icoeff)//
     +       '.asc'
      fileout=working_dir(1:lenchar(working_dir))//'fof2'//coeff(icoeff)//
     +       '.da'
      open(19,file=filein,status='old')
      rewind(19)
      read(19,'(a)') title
      open(20,file=fileout,form='unformatted',access='direct',recl=7904)
      write(*,101) fileout(1:lenchar(fileout)),filein(1:lenchar(filein)),
     +             title(1:lenchar(title))
101   format(' Creating:',a,' from:',a,' title=',a)
      do 100 month=1,12
      read(19,1) mon
1     format(6x,i2)
      if(mon.ne.month) stop 'month record does not match'
      read(19,3) XF2COF
3     format(6e15.8)
      write(20,rec=month) XF2COF
100   continue
      close(20)
200   close(19)
      write(*,'('' Creating:fof2daly.bin  from:fof2daly.asc'')')
      OPEN (21,FILE=working_dir(1:lenchar(working_dir))//"fof2daly.asc",
     +      STATUS='OLD')
      REWIND(21)
      OPEN (22,FILE=working_dir(1:lenchar(working_dir))//"fof2daly.bin",
     +      form='unformatted')
      REWIND(22)
      read(21,'(a)') title
      write(*,'(1x,a)') title(1:70)
      DO 10 KFOF2R=1,9
      read(21,'(a)') title
      write(*,'(1x,a)') title(1:70)
      READ (21,*) XF2COF
10    write(22) xf2cof
      close(22)
      close(21)
      STOP 'foF2 BINARY COEFFICIENTS created'
      END
