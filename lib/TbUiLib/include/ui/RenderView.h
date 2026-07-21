/*
 Copyright (C) 2010 Kristian Duske

 This file is part of TrenchBroom.

 TrenchBroom is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 TrenchBroom is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with TrenchBroom. If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#include <QCursor>
#include <QElapsedTimer>
#include <QOpenGLWidget>
#include <QPoint>
#include <QPointF>

#include "Color.h"
#include "NotifierConnection.h"
#include "ui/InputEvent.h"

#include <optional>
#include <string>

class QOpenGLFunctions_2_1;

namespace tb
{
namespace gl
{
class FontManager;
class Gl;
class ShaderManager;
class VboManager;
} // namespace gl

namespace ui
{
class AppController;

class RenderView : public QOpenGLWidget, public InputEventProcessor
{
  Q_OBJECT
private:
  /**
   * State kept while the mouse cursor is locked, see lockMouseCursor.
   */
  struct MouseCursorLock
  {
    /** The cursor shape to restore once the cursor is released. */
    QCursor cursor;
    /** The screen position to return the cursor to once it is released. */
    QPoint origin;
    /** The screen position that the next motion is measured against. */
    QPointF lastPos;
    /**
     * The screen position the cursor was last warped away from, as long as motion events
     * predating that warp may still be delivered. See mouseMoveEvent.
     */
    std::optional<QPointF> warpedFrom;
    /** The widget position reported to the event recorder, see mouseMoveEvent. */
    QPointF reportedPos;
  };

  Color m_focusColor;
  AppController& m_appController;
  InputEventRecorder m_eventRecorder;
  std::optional<MouseCursorLock> m_mouseCursorLock;

  NotifierConnection m_notifierConnection;

private: // FPS counter
  // stats since the last counter update
  int m_framesRendered = 0;
  int m_maxFrameTimeMsecs = 0;
  // other
  int64_t m_lastFPSCounterUpdate = 0;
  QElapsedTimer m_timeSinceLastFrame;

protected:
  std::string m_currentFPS;

protected:
  explicit RenderView(AppController& appController, QWidget* parent = nullptr);

public:
  ~RenderView() override;

protected: // QWindow overrides
  void keyPressEvent(QKeyEvent* event) override;
  void keyReleaseEvent(QKeyEvent* event) override;
  void mouseDoubleClickEvent(QMouseEvent* event) override;
  void mouseMoveEvent(QMouseEvent* event) override;
  void mousePressEvent(QMouseEvent* event) override;
  void mouseReleaseEvent(QMouseEvent* event) override;
  void wheelEvent(QWheelEvent* event) override;
  bool event(QEvent* event) override;

protected:
  /**
   * Hides the mouse cursor and keeps it away from the edges of the screen, or releases it
   * again. While the cursor is locked, mouse motion is still reported in full, so the
   * user can keep moving the mouse in one direction indefinitely without running into the
   * edge of the screen. Releasing the cursor reveals it where it was locked.
   */
  void lockMouseCursor(bool locked);

private:
  void recordLockedMouseMoveEvent(const QMouseEvent& event);

protected:
  gl::VboManager& vboManager();
  gl::FontManager& fontManager();
  gl::ShaderManager& shaderManager();

  int depthBits() const;
  bool multisample() const;

protected: // QOpenGLWidget overrides
  void initializeGL() override;
  void paintGL() override;
  void resizeGL(int w, int h) override;

private:
  void render();
  void processInput();
  void clearBackground(gl::Gl& gl);
  void renderFocusIndicator(gl::Gl& gl);

  QOpenGLFunctions_2_1& glFunctions();

protected:
  // called by initializeGL by default
  virtual bool doInitializeGL();

private:
  virtual const Color& getBackgroundColor();
  virtual void updateViewport(int x, int y, int width, int height);
  virtual bool shouldRenderFocusIndicator() const = 0;
  virtual void renderContents(gl::Gl& gl) = 0;
};

} // namespace ui
} // namespace tb
