import sys
s=open(sys.argv[1],encoding='utf-8').read()
i=s.rindex('</body>')
css="<style>#top button,header button{white-space:nowrap}#pbar#pbar{margin-left:14px!important}#go#go#go{margin-left:50px!important;margin-right:44px!important}</style>"
s=s[:i]+css+s[i:]
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
