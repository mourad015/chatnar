import * as X from './taxi22.js';
import * as K from './linked.js';
import * as L3 from './louage3.js';
import { safsariScare } from './louage.js';
const TT=[(c,T)=>K.taxiDash(c,T,T,{}),(c,T)=>K.driverIn(c,T,T,{}),(c,T)=>K.backGirl(c,T,T,{}),(c,T)=>K.driverWin(c,T,T,{}),(c,T)=>L3.safReveal(c,T,T,{}),(c,T)=>K.station(c,T,T,{taxi:1}),(c,T)=>profile(c,T,T,{}),(c,T)=>K.taxiBridge(c,T,T,{})];
TT.forEach((f,i)=>S(i*2,(c,T,u)=>f(c,T)));
