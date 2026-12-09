package wsconn

/*
wsconn
	About:
		Adapter for representing the WebSocket connection as a net.Conn object. Users should not call
		Read() or Write() directly. Only call ReadJSON() and WriteJSON() before the connection is passed
		to the multiplexer.
*/

import (
	"encoding/binary"
	"encoding/json"
	"errors"
	"io"
	"net"
	"sync"
	"time"

	"github.com/gorilla/websocket"
)

type WsNetConn struct {
	conn *websocket.Conn

	readMux  sync.Mutex
	writeMux sync.Mutex

	reader io.Reader
}

func NewWsNetConn(conn *websocket.Conn) *WsNetConn {
	return &WsNetConn{conn: conn}
}

func (w *WsNetConn) Read(data []byte) (int, error) {
	w.readMux.Lock()
	defer w.readMux.Unlock()

	for {
		if w.reader == nil {
			msgType, r, err := w.conn.NextReader()
			if err != nil {
				return 0, err
			}
			if msgType != websocket.BinaryMessage {
				continue
			}
			w.reader = r
		}

		n, err := w.reader.Read(data)
		if errors.Is(err, io.EOF) {
			w.reader = nil
			if n > 0 {
				return n, nil
			}
			continue
		}
		return n, err
	}
}

func (w *WsNetConn) Write(data []byte) (int, error) {
	w.writeMux.Lock()
	defer w.writeMux.Unlock()

	writer, err := w.conn.NextWriter(websocket.BinaryMessage)
	if err != nil {
		return 0, err
	}

	n, err := writer.Write(data)
	if err != nil {
		writer.Close()
		return n, err
	}

	return n, writer.Close()
}

func (w *WsNetConn) Close() error {
	return w.conn.Close()
}

func (w *WsNetConn) LocalAddr() net.Addr {
	return w.conn.LocalAddr()
}

func (w *WsNetConn) RemoteAddr() net.Addr {
	return w.conn.RemoteAddr()
}

func (w *WsNetConn) SetDeadline(t time.Time) error {
	if err := w.SetReadDeadline(t); err != nil {
		return err
	}

	return w.SetWriteDeadline(t)
}

func (w *WsNetConn) SetReadDeadline(t time.Time) error {
	return w.conn.SetReadDeadline(t)
}

func (w *WsNetConn) SetWriteDeadline(t time.Time) error {
	return w.conn.SetWriteDeadline(t)
}

/*
WriteJSON

	About:
		Helper function to write to wrapped websocket connection before it is passed off to multiplexer.
		*** DO NOT CALL THIS FUNCTION AFTER CONNECTION IS PASSED TO MULTIPLEXER ***
	Returns:
		Error if any
*/
func WriteJSON(w io.Writer, msg any) error {
	body, err := json.Marshal(msg)
	if err != nil {
		return err
	}

	var length [4]byte
	binary.BigEndian.PutUint32(length[:], uint32(len(body)))

	if err := writeAll(w, length[:]); err != nil {
		return err
	}

	return writeAll(w, body)
}

/*
ReadJSON

	About:
		Helper function to read from wrapped websocket connection before it is passed off to multiplexer.
		*** DO NOT CALL THIS FUNCTION AFTER CONNECTION IS PASSED TO MULTIPLEXER ***
	Returns:
		Error if any
*/
func ReadJSON(r io.Reader, msg any) error {
	var length [4]byte
	if _, err := io.ReadFull(r, length[:]); err != nil {
		return err
	}

	n := binary.BigEndian.Uint32(length[:])
	body := make([]byte, n)

	if _, err := io.ReadFull(r, body); err != nil {
		return err
	}

	return json.Unmarshal(body, msg)
}

/*
writeAll

	About:
		Helper function for WriteJSON() to write all bytes to stream.
	Returns:
		Error if any
*/
func writeAll(w io.Writer, data []byte) error {
	for len(data) > 0 {
		n, err := w.Write(data)
		if err != nil {
			return err
		}
		data = data[n:]
	}
	return nil
}
