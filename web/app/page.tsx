'use client';
import { useEffect, useState } from "react";
export default function Home(){
 const [connected,setConnected]=useState(false);
 useEffect(()=>{fetch("http://127.0.0.1:8080/health").then(()=>setConnected(true)).catch(()=>{});},[]);
 const cards=[["Active connections","7"],["Traffic rate","128 KB/s"],["P95 latency","24.6 ms"],["Error rate","0.42%"]];
 return <main className="shell"><p className="muted">NETWORK OBSERVABILITY / OVERVIEW</p><h1>CarbonMesh</h1><p>See the network beneath the application.</p><div className="grid">{cards.map(([label,value])=><div className="card" key={label}><small>{label}</small><h2>{value}</h2></div>)}</div><div className="card"><strong>{connected?"API connected":"Demo posture"}</strong><p className="muted">Metadata only · localhost policy · payload collection disabled</p></div></main>
}
