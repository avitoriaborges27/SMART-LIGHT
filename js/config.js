export const TOPICS={sensor:'smartlight/sensor',lamp:'smartlight/lampada/estado',lampCmd:'smartlight/lampada/comando',mode:'smartlight/modo/estado',modeCmd:'smartlight/modo/comando',timeCmd:'smartlight/tempo/comando',time:'smartlight/tempo/estado',status:'smartlight/status',events:'smartlight/eventos'};
export const defaults={host:'',port:'8884',path:'/mqtt',user:'',password:'',device:'ESP32-01',reconnect:true};
export function loadConfig(){try{return {...defaults,...JSON.parse(localStorage.getItem('sl-config')||'{}'),password:''}}catch{return {...defaults}}}
export function saveConfig(c){const {password,...safe}=c;try{localStorage.setItem('sl-config',JSON.stringify(safe))}catch{}}
export function brokerUrl(c){if(!/^[a-zA-Z0-9.-]+$/.test(c.host)||!/^\d+$/.test(c.port)||+c.port<1||+c.port>65535||!/^\/[a-zA-Z0-9/_-]*$/.test(c.path))throw Error('Informe host, porta e caminho WSS válidos.');return `wss://${c.host}:${c.port}${c.path}`}
