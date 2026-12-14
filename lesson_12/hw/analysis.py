import numpy as np
import matplotlib.pyplot as plt
a=np.genfromtxt("telemetry.csv",delimiter=",",skip_header=1)
b=np.loadtxt("sensors.csv",delimiter=",",skiprows=1)
t,raw,v,temp,heat,ok=a.T
assert np.all(heat[ok==0]==0)
print("Периоды",np.unique(np.diff(t)),np.unique(np.diff(b[:,0])))
print("Строки, отказы, включения",len(t),sum(ok==0),sum(np.diff(heat)>0))
fig,(ax,h)=plt.subplots(2,1,sharex=True,figsize=(10,5),height_ratios=[3,1])
original=np.where(ok,(raw*5/1023-1)*100/3,np.nan)
ax.plot(t/1000,original,alpha=.45,label="До фильтра")
ax.plot(t/1000,temp,label="После фильтра")
for y in [40,45]:ax.axhline(y,ls="--",color="grey")
ax.legend();ax.set_ylabel("Температура, °C")
h.step(t/1000,heat,where="post",label="Нагрев")
h.step(t/1000,1-ok,where="post",label="Отказ")
h.legend(loc="upper left",ncol=2);h.set_xlabel("Время, с")
fig.tight_layout();fig.savefig("temperature.png",dpi=150)
for col in [raw,v*1023/5]:
 print("СКО приращения АЦП",np.nanstd(np.diff(np.where(ok,col,np.nan))))
print("Доля тревоги B по строкам",b[:,3].mean())
for state in [0,1]:
 data=b[(b[:,3]==state)&(b[:,4]==1),1]
 print("B, число измерений, СКО A",state,len(data),data.std())
