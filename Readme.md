# MapleStory .patch dumper
## how to use
+ drag and drop exe type of patcher to this program.
+ .patch file will be dumped from the exe.

## how this works
+ find .patch FILE HEADER and dump it.
+ dumping checks checksum in WzPatch FILE HEADER.

## exe type of patcher data structure
```
PATCHER EXE DATA
.PATCH DATA // important part
MESSAGES FOR PATCHER
```

## issue
+ this program
	+ this program sometimes gets stuck.
	+ this program is bad coded.
+ some patch reader tools
	+ these tools do not support exe type of patcher.
	+ these tools checks checksum of .patch data.
+ .patch format.
	+ .patch does not have full size of own file data.