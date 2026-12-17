// zip.js — minimal ZIP (store, no compression) writer. Enough to bundle the .PRN
// files into a single download with no external dependency. CRC-32 included so any
// unzipper verifies the payload.

// CRC-32 (IEEE 802.3), table-driven.
const CRC_TABLE = (() => {
  const t = new Uint32Array(256);
  for (let n = 0; n < 256; n++) {
    let c = n;
    for (let k = 0; k < 8; k++) c = (c & 1) ? (0xEDB88320 ^ (c >>> 1)) : (c >>> 1);
    t[n] = c >>> 0;
  }
  return t;
})();

function crc32(bytes) {
  let c = 0xFFFFFFFF;
  for (let i = 0; i < bytes.length; i++) {
    c = CRC_TABLE[(c ^ bytes[i]) & 0xFF] ^ (c >>> 8);
  }
  return (c ^ 0xFFFFFFFF) >>> 0;
}

const te = new TextEncoder();

// files: [{ name, data: Uint8Array }]. Returns a Uint8Array of the ZIP.
export function buildZip(files) {
  const chunks = [];
  const central = [];
  let offset = 0;

  const dosTime = 0; // epoch-ish; fine for extraction
  const dosDate = 0x21; // 1980-01-01

  for (const { name, data } of files) {
    const nameBytes = te.encode(name);
    const crc = crc32(data);

    // local file header
    const local = new DataView(new ArrayBuffer(30));
    local.setUint32(0, 0x04034b50, true);       // signature
    local.setUint16(4, 20, true);               // version needed
    local.setUint16(6, 0, true);                // flags
    local.setUint16(8, 0, true);                // method 0 = store
    local.setUint16(10, dosTime, true);
    local.setUint16(12, dosDate, true);
    local.setUint32(14, crc, true);
    local.setUint32(18, data.length, true);     // compressed size
    local.setUint32(22, data.length, true);     // uncompressed size
    local.setUint16(26, nameBytes.length, true);
    local.setUint16(28, 0, true);               // extra len

    chunks.push(new Uint8Array(local.buffer), nameBytes, data);

    // central directory entry
    const cent = new DataView(new ArrayBuffer(46));
    cent.setUint32(0, 0x02014b50, true);        // signature
    cent.setUint16(4, 20, true);                // version made by
    cent.setUint16(6, 20, true);                // version needed
    cent.setUint16(8, 0, true);                 // flags
    cent.setUint16(10, 0, true);                // method
    cent.setUint16(12, dosTime, true);
    cent.setUint16(14, dosDate, true);
    cent.setUint32(16, crc, true);
    cent.setUint32(20, data.length, true);
    cent.setUint32(24, data.length, true);
    cent.setUint16(28, nameBytes.length, true);
    cent.setUint16(30, 0, true);
    cent.setUint16(32, 0, true);
    cent.setUint16(34, 0, true);
    cent.setUint16(36, 0, true);
    cent.setUint32(38, 0, true);                // external attrs
    cent.setUint32(42, offset, true);           // local header offset
    central.push(new Uint8Array(cent.buffer), nameBytes);

    offset += 30 + nameBytes.length + data.length;
  }

  const centralSize = central.reduce((s, b) => s + b.length, 0);
  const centralOffset = offset;

  // end of central directory
  const end = new DataView(new ArrayBuffer(22));
  end.setUint32(0, 0x06054b50, true);
  end.setUint16(4, 0, true);
  end.setUint16(6, 0, true);
  end.setUint16(8, files.length, true);
  end.setUint16(10, files.length, true);
  end.setUint32(12, centralSize, true);
  end.setUint32(16, centralOffset, true);
  end.setUint16(20, 0, true);

  const total = offset + centralSize + 22;
  const out = new Uint8Array(total);
  let p = 0;
  for (const b of [...chunks, ...central, new Uint8Array(end.buffer)]) {
    out.set(b, p);
    p += b.length;
  }
  return out;
}
